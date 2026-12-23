/* RAC5 role
 * Symbol: func_0BEE40
 * Name: CreateDriftingSprite
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Creates one drifting sprite particle. It requests a record for
 *   the list, the blend mode and the texture and returns 0 when none is free.
 *   It stores the size, color, position, velocity, gravity, speed, lifetime,
 *   drag and scale, gives the sprite a random rotation, stores the spin as the
 *   sine and cosine of the given angle, sets the fade rate to the alpha
 *   divided by the lifetime and counts the particle in D_0015B53C. It returns
 *   the particle.
 * Evidence: func_077848 asks the particle cache for a 0x6C-byte record. The
 *   stored update callback func_0C0560 relays to the accepted update of a
 *   drifting sprite, which uses the same fields for velocity, spin, gravity,
 *   drag and fading. D_001AFE00 holds the texture ids.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0BEE40, LEVEL_21.REL + 0x0BEE40; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0BEE40 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Motion {
    Vec3 velocity;
    float speed;
    float lifetime;
    float spin_sine;
    float spin_cosine;
    float drag;
    float gravity;
    float scale;
    unsigned int color;
    float fade_rate;
    short texture;
    unsigned char layer;
    unsigned char flags;
} Motion;

typedef struct Particle {
    void (*update)(struct Particle *particle);
    short pad04;
    short frame;
    unsigned int color;
    Vec3 position;
    float size;
    float sine;
    float cosine;
    Motion motion;
} Particle;

typedef struct {
    unsigned short id;
    unsigned short pad02;
} Texture;

extern Texture D_001AFE00[];
typedef struct {
    int created;
} ParticleStats;

extern ParticleStats D_0015B53C;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

extern Particle *func_077848(int list, int blend, unsigned short texture, int reserved, int sorted);
extern void func_0C0560(Particle *particle);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ float RandomUnit(void)
{
    return rand() * 4.6566129e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

static __inline__ void SetRotation(float *sine, float *cosine, float angle)
{
    float c = cosf(angle);

    *sine = SineFromCosine(angle, c);
    *cosine = c;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

Particle *func_0BEE40(int list, const Vec3 *position, const Vec3 *velocity, float size, float gravity, float speed,
                      float lifetime, float angle, float drag, unsigned int color, float scale, int blend,
                      int texture, int layer, int sorted, int frame, unsigned char flags)
{
    Particle *particle = func_077848(list, blend, D_001AFE00[texture].id, 0, sorted != 0);
    Motion *motion;

    if (particle == 0)
        return 0;
    particle->size = size;
    particle->color = color;
    particle->update = func_0C0560;
    SetRotation(&particle->sine, &particle->cosine, RandomRange(-3.1415927f, 3.1415927f));
    particle->frame = frame;
    motion = &particle->motion;
    particle->position.x = position->x;
    particle->position.y = position->y;
    particle->position.z = position->z;
    Copy(&motion->velocity, velocity);
    motion->gravity = gravity;
    motion->speed = speed;
    motion->lifetime = lifetime;
    SetRotation(&motion->spin_sine, &motion->spin_cosine, angle);
    motion->drag = drag;
    motion->scale = scale;
    motion->texture = texture;
    motion->layer = layer;
    motion->flags = flags;
    motion->color = color;
    D_0015B53C.created++;
    motion->fade_rate = (color >> 24) / lifetime;
    return particle;
}
