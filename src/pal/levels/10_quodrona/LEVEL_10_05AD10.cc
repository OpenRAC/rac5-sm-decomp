/* RAC5 role
 * Symbol: func_05AD10
 * Name: UpdatePlayerJet
 * Kind: inferred
 * Subsystem: Player / Effects
 * Confidence: medium
 * Behavior: Runs the timed jet effect of a player by the state at 0x584.
 *   State 1 draws the jet at a fixed offset with growing strength for its
 *   timer. State 2 moves the jet from the player to a point two units in front
 *   of the viewer, and at the end starts a viewer effect and a long spray. In
 *   state 3, and at random during the other states, it releases a bright and a
 *   dark drop that keep their offset from the player, until the spray timer
 *   runs out and the state returns to 0.
 * Evidence: func_05B3B0 draws the jet with the settings in D_001FD840 at the
 *   offset D_001FD8A8, func_000F68 returns the current view with D_00220D40 as
 *   fallback, func_0DD560 starts the viewer effect, and func_0E4C60 creates
 *   the drops, whose callback func_05ACC8 is set here. The game situation that
 *   sets state 1 is not known.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x05AE98
 */

/* LEVEL_10.REL:0x05AE98 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec3 position;
} Matrix;

struct JetSettings;

typedef struct {
    Matrix matrix;
    char pad_03C[0x584 - 0x3C];
    int state;
    float start_timer;
    float flight_timer;
    float spray_timer;
} Player;

typedef struct {
    char pad_00[0x34];
    float offset_x;
    float offset_z;
} DropData;

struct Drop;

struct Drop {
    void (*update)(Drop *drop);
    char pad_04[0x20];
    DropData data;
};

extern "C" {
extern const JetSettings D_001FD840;
extern const Vec3 D_001FD8A8;
extern Matrix D_00220D40;

extern int rand(void);
extern float sqrtf(float x);
extern Matrix *func_000F68(void);
extern void func_05ACC8(Drop *drop);
extern void func_05B3B0(Player *player, const Vec3 *position, const Vec3 *direction, const JetSettings *settings, float alpha);
extern void func_0DD560(int kind, const Vec3 *position, float scale, unsigned int color, float amount, float time, int mode, int index, int mask, unsigned int flags);
extern Drop *func_0E4C60(int list, const Vec3 *position, const Vec4 *velocity, float size, float gravity, float speed, float lifetime,
                         float angle, float drag, unsigned int color, float scale, int blend, int texture, int layer, int sorted, int frame, int flags);
}

static inline float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

static inline int RandomBelow(int limit)
{
    return limit ? rand() % limit : 0;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline float Lerp(const float &a, const float &b, float t)
{
    return (b - a) * t + a;
}

static inline void Mix(Vec3 *out, const Vec3 *a, const Vec3 *b, float t)
{
    out->x = Lerp(a->x, b->x, t);
    out->y = Lerp(a->y, b->y, t);
    out->z = Lerp(a->z, b->z, t);
}

static inline void Scale(Vec3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void SetLength(Vec3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    scale = length / Sqrt(square);
    Scale(v, scale);
}

extern "C" void func_05AD10(Player *player)
{
    Vec3 position;
    float left;

    switch (player->state) {
    case 0:
        break;
    case 1:
        Add(&position, &player->matrix.position, &D_001FD8A8);
        left = 1.0f - player->start_timer / (90.00179290771484f / STEP);
        func_05B3B0(player, &position, (Vec3 *)&player->matrix.forward, &D_001FD840, left);
        player->start_timer -= 1.0f;
        if (player->start_timer <= 0.0f) {
            player->start_timer = 0.0f;
            player->flight_timer = 25.000498f;
            player->state = 2;
        }
        if (player->start_timer < 33.334f && RandomBelow(3) == 0) {
            player->spray_timer = 3.3333998f;
            goto spray;
        }
        break;
    case 2: {
        Vec3 offset;
        Vec3 goal;
        Matrix *view;

        Add(&position, &player->matrix.position, &D_001FD8A8);
        left = player->flight_timer / 25.000498f;
        view = func_000F68() ? func_000F68() : &D_00220D40;
        Subtract(&offset, &position, &view->position);
        SetLength(&offset, 2.0f);
        Add(&goal, &offset, &view->position);
        Mix(&position, &position, &goal, 1.0f - left);
        func_05B3B0(player, &position, (Vec3 *)&player->matrix.forward, &D_001FD840, 1.0f);
        player->flight_timer -= 1.0f;
        if (player->flight_timer <= 0.0f) {
            func_0DD560(0, 0, 5.0f, 0xFFFFFFFF, 0.0f, 0.75f, 0, 7, 0, 0xFFFFFFFF);
            player->flight_timer = 0.0f;
            player->spray_timer = 41.667496f;
            player->state = 3;
            break;
        }
        if (RandomBelow(2) != 0)
            break;
        player->spray_timer = 3.3333998f;
    }
    case 3:
    spray:
        Copy(&position, &player->matrix.position);
        position.x += RandomRange(-0.3f, 0.3f);
        position.z += RandomRange(-0.3f, 0.3f);
        {
            Vec4 velocity = { 0.0f };
            int i;

            velocity.y = 0.018f;
            for (i = 0; i < 1; i++) {
                float life = RandomRange(16.667f, (90.00179290771484f / STEP));
                float fade = life - 8.3335f;
                Drop *drop = func_0E4C60(1, &position, &velocity, 0.05f, 0.0f, life, fade, (3.0f / 50.0f), 0.0f, 0xFFFF4020, 1.0f, 3, 2, 1, 0, 0, 0);

                if (drop) {
                    DropData *data;

                    drop->update = func_05ACC8;
                    data = &drop->data;
                    data->offset_x = position.x - player->matrix.position.x;
                    data->offset_z = position.z - player->matrix.position.z;
                }
                drop = func_0E4C60(0, &position, &velocity, 0.035f, 0.0f, life, fade, -(3.0f / 100.0f), 0.0f, 0x99FFC0A0, 1.0f, 1, 0x27, 1, 0, 0, 0);
                if (drop) {
                    DropData *data;

                    drop->update = func_05ACC8;
                    data = &drop->data;
                    data->offset_x = position.x - player->matrix.position.x;
                    data->offset_z = position.z - player->matrix.position.z;
                }
            }
        }
        player->spray_timer -= 1.0f;
        if (player->spray_timer <= 0.0f) {
            player->spray_timer = 0.0f;
            player->state = 0;
        }
        break;
    }
}
