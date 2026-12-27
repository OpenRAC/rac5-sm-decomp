/* RAC5 role
 * Symbol: func_133E90
 * Name: StartEmitter
 * Kind: descriptive
 * Subsystem: Particles
 * Confidence: medium
 * Behavior: Sets up one emitter record from its source object. It copies the
 *   orientation and position of the source, normalizes the three axes and
 *   keeps the length of the third one as the scale. The lifetime comes from
 *   the settings, or is practically endless when it is 0 or less; the speed
 *   and a second rate are picked between their limits with a random sequence
 *   that starts from the given number, and are turned from units per second
 *   into units per frame. The direction is either random, with a random roll
 *   angle, or built from the yaw and pitch angles of the settings, which are
 *   in degrees.
 * Evidence: func_0E9728 copies the matrix; the seed steps with the constants
 *   16807, 127773 and 2836 of the usual minimal random generator. The factors
 *   1/25, pi/180 and pi/5400 show the units. The use of the record as an
 *   emitter is inferred from its values; no caller is described yet.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x135588
 */

/* LEVEL_15.REL:0x135588 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axes_00[3];
    float pos_24[3];
    float life_30;
    float speed_34;
    float turn_38;
    float roll_3C;
    float scale_40;
    Vec3 dir_44;
} Emitter;

typedef struct {
    float life_00;
    float speed_min_04;
    float speed_max_08;
    float turn_min_0C;
    float turn_max_10;
    unsigned char random_14;
    char pad_15[3];
    float roll_18;
    float yaw_1C;
    float pitch_20;
} Settings;

typedef struct {
    char pad_00[0x20];
    Vec3 axis_20;
    char pad_2C[0x54 - 0x2C];
    Settings *settings_54;
} Source;

extern void func_0E9728(Emitter *d, Source *s);
extern float sqrtf(float x);
extern float cosf(float x);
extern float floorf(float x);
extern float fabsf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Normalize(Vec3 *v)
{
    float scale = 1.0f / Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float NextSeed(float seed)
{
    float k = (float)(int)(seed * 7.826379e-06f);

    return fabsf((seed - k * 127773.0f) * 16807.0f - k * 2836.0f);
}

static __inline__ float Random(float seed, float low, float high)
{
    return low + (high - low) * (seed * 4.656613e-10f);
}

static __inline__ float RandomAngle(float seed)
{
    return seed * 2.9258362e-09f - 3.1415927f;
}

static __inline__ float RandomUnit(float seed)
{
    return seed * 9.313226e-10f - 1.0f;
}

static __inline__ float WrapAngle(float a)
{
    return a - floorf(a * 0.15915494f + 0.5f) * 6.2831855f;
}

static __inline__ void SinCos(float a, float *s, float *c)
{
    *c = cosf(a);
    *s = Sqrt(1.0f - *c * *c);
    if (a < 0.0f)
        *s = -*s;
}

static __inline__ void Set(Vec3 *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline__ void SetDirection(Vec3 *d, float yaw, float pitch)
{
    float s;
    float c;
    float ps;
    float pc;

    SinCos(yaw, &s, &c);
    SinCos(pitch, &ps, &pc);
    Set(d, pc * s, -ps, pc * c);
}

void func_133E90(Emitter *o, Source *source, unsigned int start)
{
    Settings *set = source->settings_54;
    float speed_seed;
    float turn_seed;
    int i;

    func_0E9728(o, source);
    for (i = 0; i < 3; i++)
        Normalize(&o->axes_00[i]);
    o->scale_40 = Length(&source->axis_20);
    o->life_30 = set->life_00 <= 0.0f ? 1e+30f : set->life_00;
    speed_seed = start;
    o->speed_34 = Random(speed_seed, set->speed_min_04, set->speed_max_08) * (1.0f / 25.0f);
    turn_seed = NextSeed(speed_seed);
    o->turn_38 = Random(turn_seed, set->turn_min_0C, set->turn_max_10) * (0.00058177643f * STEP);
    if (set->random_14) {
        float s;
        float c;
        float z;
        float q;
        float roll_seed = NextSeed(turn_seed);
        float z_seed;

        o->roll_3C = RandomAngle(roll_seed);
        z_seed = NextSeed(roll_seed);
        z = RandomUnit(z_seed);
        SinCos(RandomAngle(NextSeed(z_seed)), &s, &c);
        q = Sqrt(1.0f - z * z);
        Set(&o->dir_44, c * q, s * q, z);
    } else {
        o->roll_3C = set->roll_18 * 0.017453292f;
        SetDirection(&o->dir_44, WrapAngle(set->yaw_1C * 0.017453292f), WrapAngle(set->pitch_20 * 0.017453292f));
    }
}
