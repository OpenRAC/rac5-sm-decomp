/* RAC5 role
 * Symbol: func_0E8D48
 * Name: InitFollowerParticle
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Gives a new particle its start values from the settings of its
 *   emitter. It picks a color between two limits, a velocity in a random
 *   direction inside a cone with a random speed, and turns that velocity with
 *   func_125E78 and the emitter matrix. It then picks a start angle, a size
 *   byte of at least 1, a delay and an alpha from 80 to 126, and stores two
 *   alpha rates that are the alpha divided by random times. Returns nothing.
 * Evidence: LEVEL_01:0x0E88A8 and LEVEL_01:0x0E8C08 call this function after
 *   they created or restarted a particle. func_125E78 is the matrix times
 *   vector routine and func_120FB8 blends two packed colors with a float. The
 *   names of the byte at 0x06 and of the cleared word at 0x54 are inferences.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0E8D48; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0E8D48 */
typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float low;
    float high;
} Range;

typedef struct {
    int low;
    int high;
} IntRange;

typedef struct {
    Range speed;
    Range angle;
    Range size;
    IntRange delay;
    IntRange time;
    float cone;
    int pad_2C;
    unsigned int color_low;
    unsigned int color_high;
} Settings;

typedef struct {
    Vec3 velocity;
    Settings *settings;
    void *matrix;
    int age;
    int delay;
    float grow;
    float shrink;
    int spin;
    float alpha;
    unsigned char size;
} Motion;

typedef struct {
    char pad_00[0x06];
    unsigned char seed;
    char pad_07;
    unsigned int color;
    char pad_0C[0x0C];
    float angle;
    unsigned int start_color;
    Vec3 velocity;
    float start_angle;
    Motion motion;
} Particle;

extern int rand(void);
extern float cosf(float angle);
extern float sinf(float angle);
extern unsigned int func_120FB8(unsigned int a, unsigned int b, float t);
extern void func_125E78(Vec3 *out, const void *matrix, const Vec3 *v);

static inline float Random(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * Random();
}

static inline int RandomInt(int count)
{
    return count != 0 ? rand() % count : 0;
}

static inline int RandomIntRange(int low, int high)
{
    return low + RandomInt(high - low);
}

static inline int IsZero(float value)
{
    return fabsf(value) <= 1e-5f;
}

static inline void Direction(Vec2 *v, float angle)
{
    v->x = cosf(angle);
    v->y = sinf(angle);
}

static inline void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void RandomCone(Vec3 *v, float cone, float speed)
{
    unsigned char zero = IsZero(cone);

    if (zero) {
        Set(v, 0.0f, speed, 0.0f);
    } else {
        Vec2 side;
        float tilt = cone * Random();
        float flat;

        Direction(&side, Random() * 2.0f * 3.1415927f);
        v->y = cosf(tilt) * speed;
        flat = sinf(tilt) * speed;
        v->x = flat * side.x;
        v->z = flat * side.y;
    }
}

void func_0E8D48(Particle *particle)
{
    Motion *motion = &particle->motion;
    Settings *settings = motion->settings;

    particle->start_color = particle->color = func_120FB8(settings->color_low, settings->color_high, Random());
    RandomCone(&motion->velocity, settings->cone, RandomRange(settings->speed.low, settings->speed.high));
    func_125E78(&particle->velocity, motion->matrix, &motion->velocity);
    particle->start_angle = particle->angle = RandomRange(settings->angle.low, settings->angle.high);
    particle->seed = RandomInt(256);
    motion->size = (int)(RandomRange(settings->size.low, settings->size.high) * 256.0f);
    if (motion->size == 0) {
        motion->size = 1;
    }
    motion->delay = RandomIntRange(settings->delay.low, settings->delay.high);
    motion->age = 0;
    motion->alpha = RandomInt(47) + 80;
    motion->spin = 0;
    motion->grow = motion->alpha / RandomIntRange(settings->time.low, settings->time.high);
    motion->shrink = -motion->alpha / RandomIntRange(settings->time.low, settings->time.high);
}
