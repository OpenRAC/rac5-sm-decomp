/* RAC5 role
 * Symbol: func_1126C0
 * Name: LaunchProjectile
 * Kind: inferred
 * Subsystem: Effects / Projectiles
 * Confidence: medium
 * Behavior: Prepares a projectile when it is spawned. It moves its drift
 *   accumulator back by half a carrier step, then draws a direction inside the
 *   forward cone, a speed between two limits and a spin axis inside a second
 *   cone from one random seed. It writes the velocity, builds the orientation
 *   from the new direction, copies the spawn point, clears the state, sets a
 *   timer of 30 and starts a timed callback with its preset.
 * Evidence: rand seeds the 16807 float generator, func_0E6C80 turns a
 *   direction inside a cone, func_0EB9C8 builds two axes from the direction
 *   and func_0FCE60 stores func_0FD598 as the callback of the timer record
 *   that func_0FD520 fills. The body is only reached through a pointer table,
 *   so the kind of object is not proven.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x1126C0, LEVEL_21.REL + 0x1126C0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x1126C0 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Config {
    char pad00[0x20];
    float cone;
    float speed_low;
    float speed_high;
    float spin_cone;
    float spin_scale;
    char pad34[0xE0];
    int preset;
} Config;

typedef struct Projectile {
    char pad000[8];
    Vec3 position;
    Vec3 velocity;
    Vec3 spin;
    float spin_w;
    char pad030[8];
    float timer;
    unsigned char state;
    char pad03D[0x2F];
    Vec3 carrier;
    char pad078[4];
    Vec3 left;
    Vec3 up;
    Vec3 forward;
    Vec3 origin;
    char pad0AC[0x64];
    int timers;
    char pad114[0x10C];
    Vec3 spawn;
    Vec3 drift;
    char pad238[0x1C];
    Config *config;
    char pad258[0x74];
    float scale;
} Projectile;

extern Vec3 D_002F3D68[2];
extern int rand(void);
extern float fabsf(float x);
extern void func_0E6C80(Vec3 *out, Vec3 *axis, float cosine, float angle);
extern void func_0EB9C8(Vec3 *left, Vec3 *up, Vec3 *forward, Vec3 *hint, Vec3 *other);
extern int *func_0FCE60(void *timers, void (*callback)(void *out, void *entry, float scale));
extern void func_0FD520(int *entry, void *preset);
extern void func_0FD598(void *out, void *entry, float scale);

/* One step of the 16807 minimal random generator, on a float seed. */
static inline float NextSeed(float seed)
{
    float q = (float)(int)(seed * 7.826379260222893e-06f);

    return fabsf((seed - q * 127773.0f) * 16807.0f - q * 2836.0f);
}

static inline float Between(float seed, float lo, float hi)
{
    return lo + (hi - lo) * (seed * 4.6566129e-10f);
}

static inline float Angle(float seed)
{
    return seed * 2.925836239953128e-09f - 3.1415927f;
}

static inline void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline void Multiply(Vec3 *d, const Vec3 *v, float k)
{
    d->x = v->x * k;
    d->y = v->y * k;
    d->z = v->z * k;
}

static inline void Scale(Vec3 *d, float k, const Vec3 *v)
{
    d->x = k * v->x;
    d->y = k * v->y;
    d->z = k * v->z;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Launch(Projectile *o, Config *config, Vec3 *spin, Vec3 *forward, Vec3 *axis, Vec3 *up)
{
    Vec3 dir;
    float seed = (float)rand();
    float seed1;
    float seed2;
    float seed3;
    float seed4;
    float speed;

    AddScaled(&o->drift, &o->drift, &o->carrier, -0.5f);
    seed1 = NextSeed(seed);
    seed2 = NextSeed(seed1);
    seed3 = NextSeed(seed2);
    seed4 = NextSeed(seed3);
    func_0E6C80(&dir, forward, Between(seed, config->cone, 1.0f), Angle(seed1));
    speed = Between(seed2, config->speed_low, config->speed_high);
    func_0E6C80(spin, up, Between(seed3, config->spin_cone, 1.0f), Angle(seed4));
    Multiply(spin, spin, config->spin_scale);
    o->spin_w = 1.0f;
    Scale(&o->velocity, speed, &dir);
    func_0EB9C8(&o->left, &o->up, &dir, up, axis);
    Copy(forward, &dir);
}

void func_1126C0(Projectile *o)
{
    Config *config = o->config;

    Launch(o, config, &o->spin, &o->forward, &D_002F3D68[0], &D_002F3D68[1]);
    Copy(&o->origin, &o->spawn);
    Copy(&o->position, &o->spawn);
    o->state = 0;
    o->timer = 30.0f;
    func_0FD520(func_0FCE60(&o->timers, func_0FD598), &config->preset);
    o->scale = 1.0f;
}
