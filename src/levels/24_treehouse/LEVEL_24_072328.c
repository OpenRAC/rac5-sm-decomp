/* RAC5 role
 * Symbol: func_072328
 * Name: Particle_SpawnHoming
 * Kind: inferred
 * Subsystem: Effects / Particle spawn
 * Confidence: medium
 * Behavior: Creates one particle with texture D_00263CA8. When one is
 *   available it stores the update callback func_072520, takes size and colour
 *   from the settings record, picks a random heading and stores its sine and
 *   cosine, copies the start point twice, stores the count, the owner and the
 *   settings, and calls func_0727A0 with both points and the settings' second
 *   value. The fourth argument is not read. Returns nothing.
 * Evidence: func_08C788 is the module's particle allocation and func_072520
 *   the per-frame update written into the first word. The heading comes from
 *   rand scaled to the range of a full turn, and its sine from the square root
 *   of one minus the squared cosine. What func_0727A0 computes from the two
 *   points is inferred only from its arguments.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x072328; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x072328 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned int color;
    float reach;
    char pad08[0x10];
    float size;
} Config;

typedef struct {
    void *owner;
    Vec3 target;
    int count;
    int tick;
    Config *config;
} Motion;

typedef struct Particle {
    void (*update)(struct Particle *particle);
    char pad04[4];
    unsigned int color;
    Vec3 position;
    float size;
    float sine;
    float cosine;
    Motion motion;
} Particle;

extern unsigned short D_00263CA8;
extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);
extern Particle *func_08C788(int kind, int mode, int texture, int flag, int unused);
extern void func_072520(Particle *particle);
extern void func_0727A0(Vec3 *position, Vec3 *target, float reach);

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656613e-10f * range + low;
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void func_072328(void *owner, Config *config, const Vec3 *position, int unused, int count)
{
    Particle *particle = func_08C788(1, 1, D_00263CA8, 0, 0);

    if (particle) {
        Motion *motion;
        float angle;
        float cosine;

        particle->update = func_072520;
        particle->size = config->size;
        particle->color = config->color;
        angle = RandomRange(-3.1415927f, 3.1415927f);
        cosine = cosf(angle);
        particle->sine = SineFromCosine(angle, cosine);
        particle->cosine = cosine;
        motion = &particle->motion;
        Copy(&particle->position, position);
        motion->count = count;
        motion->tick = 0;
        motion->owner = owner;
        motion->config = config;
        Copy(&motion->target, position);
        func_0727A0(&particle->position, &motion->target, motion->config->reach);
    }
}
