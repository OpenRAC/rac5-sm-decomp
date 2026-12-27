/* RAC5 role
 * Symbol: func_04DFB8
 * Name: UpdateTravelEffect
 * Kind: inferred
 * Subsystem: Multiplayer / Player effects
 * Confidence: medium
 * Behavior: Runs the effect that carries a player away. In state 1 a jet
 *   from above fades in on the player, in state 2 its source moves to a point
 *   two units from the camera and ends with a full-screen flash, and in state
 *   3 two glowing particles per call follow the player until the last timer
 *   runs out. During the first two states the sparks also start at random.
 * Evidence: func_04E670 emits the jet, func_000D90 returns the camera,
 *   func_0B5C90 is the viewer flash and func_0B8370 spawns the particles,
 *   whose callback func_04DF58 keeps them at an offset from the player of the
 *   stored slot. That the effect is a spawn or teleport is inferred from its
 *   shape only.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x04E080
 */

/* LEVEL_20.REL:0x04E080 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern "C" {
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float speed;
} JetSettings;

typedef struct {
    char pad_00[0x32];
    signed char owner;
    char pad_33;
    float x;
    float z;
} FollowData;

typedef struct Particle {
    void (*update)(char *particle);
    char pad_04[0x20];
    FollowData follow;
} Particle;

typedef struct {
    char pad_00[0x20];
    Vec3 forward;
    char pad_2C[4];
    Vec3 position;
    char pad_3C[0xF4 - 0x3C];
    unsigned char slot;
    char pad_F5[0x584 - 0xF5];
    int state;
    float jet_time;
    float move_time;
    float spark_time;
} Player;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
} Camera;

extern const JetSettings D_00104A40;
extern Vec3 D_00104AA8;
extern Camera D_0012DD00;

extern int rand(void);
extern float sqrtf(float x);
extern void *memset(void *out, int value, unsigned int size);
extern Camera *func_000D90(void);
extern void func_04DF58(char *particle);
extern void func_04E670(Player *player, const Vec3 *position, const Vec3 *direction, const JetSettings *settings, float alpha);
extern void func_0B5C90(int kind, void *position, float scale, unsigned int color, float amount, float time, int mode, int index, int mask, unsigned int flags);
extern Particle *func_0B8370(int list, const Vec3 *position, const Vec4 *velocity, float size, float gravity, float speed, float lifetime, float angle, float drag, float scale, unsigned int color, int blend, int texture, int layer, int sorted, int frame, int flags);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline int OneIn(int count)
{
    return rand() % count == 0;
}

static inline float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static inline float RandomRange(float low, float high)
{
    float width = high - low;

    return RandomUnit() * width + low;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    float x = a->x;
    float y = a->y;
    float z = a->z;

    d->x = x - b->x;
    d->y = y - b->y;
    d->z = z - b->z;
}

static inline void Lerp(Vec3 *d, float x, float y, float z, const Vec3 *b, float t)
{
    d->x = (b->x - x) * t + x;
    d->y = (b->y - y) * t + y;
    d->z = (b->z - z) * t + z;
}

static inline void SetLength(Vec3 *v, float length)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(squared < 2.384185791015625e-07f)) {
        float old = Sqrt(squared);
        float scale = length / old;

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

void func_04DFB8(Player *player)
{
    Vec3 position;

    switch (player->state) {
    case 0:
        break;
    case 1: {
        float ratio;

        Add(&position, &player->position, &D_00104AA8);
        ratio = player->jet_time / (90.00179290771484f / STEP);
        func_04E670(player, &position, &player->forward, &D_00104A40, 1.0f - ratio);
        player->jet_time -= 1.0f;
        if (player->jet_time <= 0.0f) {
            player->jet_time = 0.0f;
            player->move_time = 25.000498f;
            player->state = 2;
        }
        if (player->jet_time < 33.334f) {
            if (OneIn(3)) {
                player->spark_time = 3.3333998f;
                goto sparks;
            }
        }
        break;
    }
    case 2: {
        Vec3 direction;
        Vec3 goal;
        Camera *camera;
        float ratio;

        Add(&position, &player->position, &D_00104AA8);
        ratio = player->move_time / 25.000498f;
        camera = func_000D90() ? func_000D90() : &D_0012DD00;
        Sub(&direction, &position, &camera->position);
        SetLength(&direction, 2.0f);
        Add(&goal, &direction, &camera->position);
        Lerp(&position, position.x, position.y, position.z, &goal, 1.0f - ratio);
        func_04E670(player, &position, &player->forward, &D_00104A40, 1.0f);
        player->move_time -= 1.0f;
        if (player->move_time <= 0.0f) {
            func_0B5C90(0, 0, 5.0f, 0xFFFFFFFF, 0.0f, 0.75f, 0, 7, 0, 0xFFFFFFFF);
            player->move_time = 0.0f;
            player->spark_time = 41.667496f;
            player->state = 3;
        } else if (OneIn(2)) {
            player->spark_time = 3.3333998f;
            goto sparks;
        }
        break;
    }
    case 3:
    sparks: {
        Vec4 velocity;
        int count;

        Copy(&position, &player->position);
        position.x += RandomRange(-0.30000001192092896f, 0.30000001192092896f);
        position.z += RandomRange(-0.30000001192092896f, 0.30000001192092896f);
        memset(&velocity, 0, sizeof(velocity));
        velocity.y = 0.018f;
        count = 1;
        while (--count >= 0) {
            float life = RandomRange(16.667f, (90.00179290771484f / STEP));
            float solid = life - 8.3335f;
            Particle *particle;

            particle = func_0B8370(1, &position, &velocity, 0.05000000074505806f, 0.0f, life, solid, (3.0f / 50.0f), 0.0f, 1.0f, 0xFFFF4020, 3, 2, 1, 0, 0, 0);
            if (particle != 0) {
                FollowData *follow = &particle->follow;

                particle->update = func_04DF58;
                follow->owner = player->slot - 1;
                follow->x = position.x - player->position.x;
                follow->z = position.z - player->position.z;
            }
            particle = func_0B8370(0, &position, &velocity, 0.03500000014901161f, 0.0f, life, solid, -(3.0f / 100.0f), 0.0f, 1.0f, 0x99FFC0A0, 1, 39, 1, 0, 0, 0);
            if (particle != 0) {
                FollowData *follow = &particle->follow;

                particle->update = func_04DF58;
                follow->owner = player->slot - 1;
                follow->x = position.x - player->position.x;
                follow->z = position.z - player->position.z;
            }
        }
        player->spark_time -= 1.0f;
        if (player->spark_time <= 0.0f) {
            player->spark_time = 0.0f;
            player->state = 0;
        }
        break;
    }
    }
}

}
