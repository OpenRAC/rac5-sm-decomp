/* RAC5 role
 * Symbol: func_0DE8E8
 * Name: Particle_SpawnSpinning
 * Kind: inferred
 * Subsystem: Effects / Particle spawn
 * Confidence: medium
 * Behavior: Creates a particle with the texture of the given table entry and
 *   returns it, or returns zero when none is available. The particle takes its
 *   size and colour, uses func_0DEAE0 as its update and is placed by
 *   func_0DECB0 on the owner when one is given, else at the given point. It
 *   stores life, fade time, the sine and cosine of the angle, growth, delay,
 *   owner and radius. A nonzero delay hides the colour at first, and the fade
 *   step is the colour's alpha divided by the visible time plus 0.95.
 * Evidence: func_08C788 allocates a particle and D_00263C80 is read as
 *   four-byte entries that start with a texture number. The meaning of growth,
 *   delay and radius follows from the per-frame update in the same module and
 *   is inferred.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0DE8E8; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0DE8E8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float life;
    float fade_time;
    float sine;
    float cosine;
    float growth;
    float delay;
    unsigned int color;
    void *owner;
    float radius;
    unsigned char fade_step;
} Motion;

typedef struct Particle {
    void (*update)(struct Particle *particle);
    char pad04[4];
    unsigned int color;
    Vec3 position;
    float size;
    float spin_x;
    float spin_y;
    Motion motion;
} Particle;

typedef struct {
    unsigned short texture;
    unsigned short pad02;
} TextureEntry;

extern TextureEntry D_00263C80[];
extern float cosf(float angle);
extern float sqrtf(float value);
extern Particle *func_08C788(int kind, int mode, int texture, int flag, int unused);
extern void func_0DEAE0(Particle *particle);
extern void func_0DECB0(Particle *particle, void *owner);

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

Particle *func_0DE8E8(int kind, const Vec3 *position, unsigned int color, void *owner, int mode, int index, float size, float life, float fade_time, float angle, float growth, float delay, float radius)
{
    Particle *particle = func_08C788(kind, mode, D_00263C80[index].texture, 1, 1);
    Motion *motion;
    float cosine;

    if (particle == 0)
        return 0;
    particle->size = size;
    particle->color = color;
    particle->update = func_0DEAE0;
    if (owner != 0) {
        func_0DECB0(particle, owner);
    } else {
        particle->position.x = position->x;
        particle->position.y = position->y;
        particle->position.z = position->z;
    }
    motion = &particle->motion;
    motion->life = life;
    motion->fade_time = fade_time;
    cosine = cosf(angle);
    particle->motion.sine = SineFromCosine(angle, cosine);
    particle->motion.cosine = cosine;
    motion->growth = growth;
    motion->owner = owner;
    motion->radius = radius;
    motion->delay = delay;
    motion->color = color;
    if (delay != 0.0f)
        particle->color = 0;
    motion->fade_step = (float)(color >> 24) / (life - fade_time + 0.95f);
    return particle;
}
