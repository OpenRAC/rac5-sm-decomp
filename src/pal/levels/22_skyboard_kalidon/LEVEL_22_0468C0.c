/* RAC5 role
 * Symbol: func_0468C0
 * Name: UpdateGuidedRide
 * Kind: descriptive
 * Subsystem: Player / Guided ride
 * Confidence: medium
 * Behavior: Moves the player during a guided ride. In phase 1 the position
 *   and the forward vector are blended over about 10 frames from the stored
 *   start pose to the target pose, 1.5 units below the target point; near the
 *   end of the animation the pose is set exactly and phase 2 starts. Phase 2
 *   waits for the animation to end. In phases 2 and 3 the player moves along
 *   the ride with a speed that grows to 0.3 and drops an effect every third
 *   frame. Two units before the end the sound stops and the player leaves the
 *   ride with its last movement as velocity.
 * Evidence: The start pose and the counters are fields of the shared record
 *   D_0018A8C8. func_06F590 and func_06F5B8 read the progress of the
 *   animation, func_0D5840 starts effect 15 and the named import
 *   SND_StopPositionalSound stops the voice. The kind of ride is unknown.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0469C8
 */

/* LEVEL_22.REL:0x0469C8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct TargetReference {
    char pad_00[4];
    const Vec3 *point_04;
} TargetReference;

typedef struct Ride {
    Vec4 movement_00;
    Vec4 forward_10;
    const TargetReference *target_20;
    float length_24;
} Ride;

typedef struct Configuration {
    char pad_00[0x54];
    const Ride *ride_54;
} Configuration;

typedef struct SND_Positional SND_Positional;

typedef struct RideState {
    Vec4 start_position_00;
    Vec4 start_forward_10;
    const Configuration *configuration_20;
    int phase_24;
    float age_28;
    float distance_2C;
    float speed_30;
    SND_Positional *sound_34;
} RideState;

typedef struct Player {
    char pad_000[0x30];
    Vec4 position_030;
    char pad_040[0x102 - 0x40];
    unsigned short state_102;
    char pad_104[4];
    unsigned short phase_108;
    char pad_10A[0x134 - 0x10A];
    int word_134;
    char pad_138[0x168 - 0x138];
    int support_168;
    char pad_16C[0x1B4 - 0x16C];
    Vec4 velocity_1B4;
    char pad_1C4[0x200 - 0x1C4];
    Vec4 forward_200;
    char pad_210[0x23C - 0x210];
    float speed_23C;
    float speed_240;
    int word_244;
    char pad_248[0x59C - 0x248];
    void *body_59C;
} Player;

extern RideState D_0018A8C8;
extern struct {
    unsigned int frame;
} D_00153338;
extern const Vec3 D_00175308;

extern void *memset(void *destination, int value, unsigned int size);
extern void func_0467F0(Player *player);
extern float func_06F590(void *body);
extern int func_06F5B8(void *body, int track);
extern void func_0D5840(unsigned int index, Vec3 *position);
extern void SND_StopPositionalSound(SND_Positional *sound, int fade) __asm__("SND_StopPositionalSound__FP14SND_Positionalb");

static inline void Clear(void *data, unsigned int size)
{
    memset(data, 0, size);
}

static inline float SmoothStep(const float *start, const float *end, float t)
{
    float square;

    if (t <= 0.0001f)
        return *start;
    if (t >= 0.999f)
        return *end;
    square = t * t;
    return (*end - *start) * (square * -2.0f * t + square * 3.0f) + *start;
}

static inline void SmoothStepVector(Vec3 *d, const Vec3 *start, const Vec3 *end, float t)
{
    d->x = SmoothStep(&start->x, &end->x, t);
    d->y = SmoothStep(&start->y, &end->y, t);
    d->z = SmoothStep(&start->z, &end->z, t);
}

static inline void Copy4(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static inline void Scale(Vec3 *d, const Vec3 *s, float k)
{
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

static inline void Add(Vec3 *d, const Vec3 *s)
{
    d->x += s->x;
    d->y += s->y;
    d->z += s->z;
}

static inline void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    float x = b->x * k;
    float y = b->y * k;
    float z = b->z * k;

    d->x = a->x + x;
    d->y = a->y + y;
    d->z = a->z + z;
}

void func_0468C0(Player *player)
{
    const Ride *ride = D_0018A8C8.configuration_20->ride_54;
    const Vec3 *target = ride->target_20->point_04;
    Vec4 goal;
    Vec4 offset;
    Vec3 effect;
    float t;

    Clear(&offset, sizeof(offset));
    offset.x = target->x;
    offset.y = target->y - 1.5f;
    offset.z = target->z;
    goal = offset;
    switch (player->phase_108) {
    case 1:
        D_0018A8C8.age_28 += 1.0f;
        t = D_0018A8C8.age_28 / (15.000597f / STEP / STEP);
        if (t > 1.0f)
            t = 1.0f;
        SmoothStepVector((Vec3 *)&player->forward_200, (const Vec3 *)&D_0018A8C8.start_forward_10, (const Vec3 *)&ride->forward_10, t);
        SmoothStepVector((Vec3 *)&player->position_030, (const Vec3 *)&D_0018A8C8.start_position_00, (const Vec3 *)&goal, t);
        func_0467F0(player);
        if (func_06F590(player->body_59C) > 0.46666667f) {
            Copy4(&player->position_030, &goal);
            Copy4(&player->forward_200, &ride->forward_10);
            D_0018A8C8.phase_24 = 2;
            D_0018A8C8.speed_30 = 0.0f;
        }
        break;
    case 2:
        if (func_06F5B8(player->body_59C, 0))
            D_0018A8C8.phase_24 = 3;
    case 3:
        func_0467F0(player);
        D_0018A8C8.speed_30 += 0.00576f;
        if (D_0018A8C8.speed_30 > (0.3f * STEP))
            D_0018A8C8.speed_30 = (0.3f * STEP);
        Scale((Vec3 *)&offset, (const Vec3 *)&ride->movement_00, D_0018A8C8.speed_30);
        Add((Vec3 *)&player->position_030, (const Vec3 *)&offset);
        D_0018A8C8.distance_2C += D_0018A8C8.speed_30;
        if (D_00153338.frame % 3 == 0) {
            AddScaled(&effect, (const Vec3 *)&player->position_030, &D_00175308, 1.5f);
            func_0D5840(15, &effect);
        }
        if (D_0018A8C8.distance_2C >= ride->length_24 - 2.0f) {
            SND_StopPositionalSound(D_0018A8C8.sound_34, 1);
            player->state_102 = 4;
            Copy4(&player->velocity_1B4, &offset);
            player->support_168 = 2;
            player->velocity_1B4.y = 0.0f;
            player->word_134 = 0;
            player->speed_240 = player->speed_23C = D_0018A8C8.speed_30;
            player->word_244 = 0;
        }
        break;
    }
}
