/* RAC5 role
 * Symbol: func_19DC90
 * Name: HeavyTorsoShrapnelUpdate
 * Kind: descriptive
 * Subsystem: Particles / Shrapnel
 * Confidence: medium
 * Behavior: Moves one piece of torso shrapnel and runs its particle
 *   emitters. A one-shot burst fires at the position when its countdown ends.
 *   In mode 0 the piece leaves a trail along its normalized velocity and
 *   sometimes emits a spray in the opposite direction; otherwise, while enough
 *   life is left, it sometimes emits a particle at a random point inside a
 *   sphere around the position.
 * Evidence: The class table names this slot HeavyTorsoShrapnel update.
 *   func_0FB378 starts the burst effect, func_0EB000 emits along a direction
 *   with its own time accumulator, func_0E7968 and func_0E77F8 spawn from the
 *   D_0026DE38 configuration. The meaning of mode 0 and of the configuration
 *   names is inferred from use.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x19F030
 */

/* LEVEL_08.REL:0x19F030 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct MotionConfig {
    float radius;
    float glow_life;
} MotionConfig;

typedef struct SpawnConfig SpawnConfig;
typedef struct TrailConfig TrailConfig;

typedef struct Motion {
    Vec3 velocity;
    char pad0C[0x18];
    float trail_time;
    float burst_time;
} Motion;

typedef struct Shrapnel {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[9];
    unsigned char mode;
    char pad46[0x12];
    Motion *motion;
    char pad5C[0x14];
    float life;
} Shrapnel;

extern MotionConfig D_0026DDF0;
extern SpawnConfig D_0026DE38;
extern TrailConfig D_003E6DA0;
extern void func_0FB378(unsigned int index, Vec3 *pos);
extern int func_20E018(Shrapnel *o, Motion *motion, MotionConfig *config, float scale);
extern void func_0EB000(Vec3 *pos, Vec3 *dir, TrailConfig *config, float *time);
extern void func_0E7968(Vec3 *pos, Vec3 *dir, SpawnConfig *config, void *attachment);
extern void func_0E77F8(Vec3 *pos, SpawnConfig *config, void *attachment);
extern int rand(void);
extern float sqrtf(float x);
extern float cosf(float x);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline unsigned char Normalize(Vec3 *out, const Vec3 *in)
{
    float sq = in->x * in->x + in->y * in->y + in->z * in->z;
    float inv;

    if (sq < 2.3841858e-07f)
        return 0;
    inv = 1.0f / sqrtf(sq);
    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
    return 1;
}

static inline float Random(void)
{
    return (float)rand() * 4.656613e-10f;
}

static inline float RandomUpTo(float limit)
{
    return limit * ((float)rand() * 4.656613e-10f);
}

static inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    float x = b->x * scale;
    float y = b->y * scale;
    float z = b->z * scale;

    out->x = a->x + x;
    out->y = a->y + y;
    out->z = a->z + z;
}

static inline void RandomDirection(Vec3 *out)
{
    float angle;
    float c;
    float s;
    float sq;
    float len;

    out->z = (float)rand() * 9.313226e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-09f - 3.1415927f;
    c = cosf(angle);
    s = Sqrt(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    sq = 1.0f - out->z * out->z;
    len = sqrtf(sq);
    out->x = c * len;
    out->y = s * len;
}

void func_19DC90(Shrapnel *o)
{
    Motion *motion = o->motion;
    Vec3 dir;

    func_20E018(o, motion, &D_0026DDF0, 1.0f);
    if (motion->burst_time != -1.0f) {
        motion->burst_time -= (1.0f / 25.0f);
        if (motion->burst_time <= 0.0f) {
            func_0FB378(0, &o->pos);
            motion->burst_time = -1.0f;
        }
    }
    if (o->mode == 0) {
        if (Normalize(&dir, &motion->velocity)) {
            func_0EB000(&o->pos, &dir, &D_003E6DA0, &motion->trail_time);
            if (Random() <= (0.16666667f * STEP)) {
                dir.x = -dir.x;
                dir.y = -dir.y;
                dir.z = -dir.z;
                func_0E7968(&o->pos, &dir, &D_0026DE38, 0);
            }
        }
    } else if (D_0026DDF0.glow_life <= o->life && Random() <= (1.0f / 100.0f)) {
        RandomDirection(&dir);
        AddScaled(&dir, &o->pos, &dir, RandomUpTo(D_0026DDF0.radius));
        func_0E77F8(&dir, &D_0026DE38, 0);
    }
}
