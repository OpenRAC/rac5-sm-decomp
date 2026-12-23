/* RAC5 role
 * Symbol: func_04D268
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
 * Evidence: func_04D908 draws the jet with the settings in D_001494C0 at the
 *   offset D_00149528, func_000CC0 returns the current view with D_0016C540 as
 *   fallback, func_0BC760 starts the viewer effect, and func_0BEE40 creates
 *   the drops, whose callback func_04D220 is set here. The game situation that
 *   sets state 1 is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x04D268, LEVEL_21.REL + 0x04D268; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x04D268 */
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
extern const JetSettings D_001494C0;
extern const Vec3 D_00149528;
extern Matrix D_0016C540;

extern int rand(void);
extern float sqrtf(float x);
extern Matrix *func_000CC0(void);
extern void func_04D220(Drop *drop);
extern void func_04D908(Player *player, const Vec3 *position, const Vec3 *direction, const JetSettings *settings, float alpha);
extern void func_0BC760(int kind, const Vec3 *position, float scale, unsigned int color, float amount, float time, int mode, int index, int mask, unsigned int flags);
extern Drop *func_0BEE40(int list, const Vec3 *position, const Vec4 *velocity, float size, float gravity, float speed, float lifetime,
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

extern "C" void func_04D268(Player *player)
{
    Vec3 position;
    float left;

    switch (player->state) {
    case 0:
        break;
    case 1:
        Add(&position, &player->matrix.position, &D_00149528);
        left = 1.0f - player->start_timer / 90.00179290771484f;
        func_04D908(player, &position, (Vec3 *)&player->matrix.forward, &D_001494C0, left);
        player->start_timer -= 1.0f;
        if (player->start_timer <= 0.0f) {
            player->start_timer = 0.0f;
            player->flight_timer = 30.00059700012207f;
            player->state = 2;
        }
        if (player->start_timer < 40.00079727172852f && RandomBelow(3) == 0) {
            player->spray_timer = 4.000079631805420f;
            goto spray;
        }
        break;
    case 2: {
        Vec3 offset;
        Vec3 goal;
        Matrix *view;

        Add(&position, &player->matrix.position, &D_00149528);
        left = player->flight_timer / 30.00059700012207f;
        view = func_000CC0() ? func_000CC0() : &D_0016C540;
        Subtract(&offset, &position, &view->position);
        SetLength(&offset, 2.0f);
        Add(&goal, &offset, &view->position);
        Mix(&position, &position, &goal, 1.0f - left);
        func_04D908(player, &position, (Vec3 *)&player->matrix.forward, &D_001494C0, 1.0f);
        player->flight_timer -= 1.0f;
        if (player->flight_timer <= 0.0f) {
            func_0BC760(0, 0, 5.0f, 0xFFFFFFFF, 0.0f, 0.75f, 0, 7, 0, 0xFFFFFFFF);
            player->flight_timer = 0.0f;
            player->spray_timer = 50.00099563598633f;
            player->state = 3;
            break;
        }
        if (RandomBelow(2) != 0)
            break;
        player->spray_timer = 4.000079631805420f;
    }
    case 3:
    spray:
        Copy(&position, &player->matrix.position);
        position.x += RandomRange(-0.3f, 0.3f);
        position.z += RandomRange(-0.3f, 0.3f);
        {
            Vec4 velocity = { 0.0f };
            int i;

            velocity.y = 0.015000000596046448f;
            for (i = 0; i < 1; i++) {
                float life = RandomRange(20.000398635864258f, 90.00179290771484f);
                float fade = life - 10.000199317932129f;
                Drop *drop = func_0BEE40(1, &position, &velocity, 0.05f, 0.0f, life, fade, 0.05000000447034836f, 0.0f, 0xFFFF4020, 1.0f, 3, 2, 1, 0, 0, 0);

                if (drop) {
                    DropData *data;

                    drop->update = func_04D220;
                    data = &drop->data;
                    data->offset_x = position.x - player->matrix.position.x;
                    data->offset_z = position.z - player->matrix.position.z;
                }
                drop = func_0BEE40(0, &position, &velocity, 0.035f, 0.0f, life, fade, -0.02500000223517418f, 0.0f, 0x99FFC0A0, 1.0f, 1, 0x27, 1, 0, 0, 0);
                if (drop) {
                    DropData *data;

                    drop->update = func_04D220;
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
