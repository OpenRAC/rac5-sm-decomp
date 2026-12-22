/* RAC5 role
 * Symbol: func_0CC4B8
 * Name: EmitParticlesFromSphere
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Emits the requested number of particles in batches as large as
 *   the stream grants and stops early when it grants none. Each particle
 *   starts at a random radius in a random direction around the emitter's
 *   center and moves outward. Its size, life, speed and brightness are drawn
 *   from the ranges of the particle type; the brightness scales the three
 *   color channels while the alpha stays unchanged. The remaining life is
 *   reduced by the given time, which grows by one step for each particle.
 * Evidence: func_07B5A8 returns the elements and their number, the random
 *   numbers come from a 16807 minimal generator seeded once with rand, and
 *   cosf and sqrtf turn two of them into a uniform direction. Each 0x2C-byte
 *   element keeps its color and a pointer to its type. Which effects use this
 *   emitter is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0CC4B8; 22 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x0CC4B8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float size_min;
    float size_max;
    float life_min;
    float life_max;
    float speed_min;
    float speed_max;
    float bright_min;
    float bright_max;
    char pad_20[8];
    unsigned int color;
} ParticleType;

typedef struct {
    Vec3 position;
    float radius_min;
    float radius_max;
    ParticleType *type;
} Emitter;

typedef struct {
    float left;
    float rate;
    Vec3 position;
    Vec3 velocity;
    unsigned int color;
    float size;
    ParticleType *type;
} Particle;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Particle *func_07B5A8(int *granted, int stream, int count);

static __inline__ float NextRandom(float seed)
{
    float quotient = (float)(int)(seed * 7.826379260222893e-06f);

    return __builtin_fabsf((seed - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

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

static __inline__ void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void func_0CC4B8(int stream, Emitter *emitter, int count, float time, float step)
{
    ParticleType *type = emitter->type;
    float radius_min = emitter->radius_min;
    float radius_scale = (emitter->radius_max - emitter->radius_min) * 4.656612873077393e-10f;
    float size_min = type->size_min;
    float size_scale = (type->size_max - type->size_min) * 4.656612873077393e-10f;
    float life_min = type->life_min;
    float life_scale = (type->life_max - type->life_min) * 4.656612873077393e-10f;
    float speed_min = type->speed_min;
    float speed_scale = (type->speed_max - type->speed_min) * 4.656612873077393e-10f;
    float bright_min = type->bright_min;
    float bright_scale = (type->bright_max - type->bright_min) * 4.656612873077393e-10f;
    float red = (float)(type->color & 0xFF);
    float green = (float)((type->color >> 8) & 0xFF);
    float blue = (float)((type->color >> 16) & 0xFF);
    unsigned int alpha = type->color >> 24;
    float x = emitter->position.x;
    float y = emitter->position.y;
    float z = emitter->position.z;
    float age = time;
    float seed = (float)rand();
    int granted;

    do {
        Particle *particle = func_07B5A8(&granted, stream, count);
        Particle *end;

        if (granted == 0) {
            break;
        }
        end = particle + granted;
        for (; particle != end; particle++) {
            float radius, size, life, speed, bright, angle, cosine, sine, radial, rate;
            float dx, dy, dz;
            float first, second, third, fourth, fifth, sixth;

            radius = radius_min + radius_scale * seed;
            first = NextRandom(seed);
            size = size_min + size_scale * first;
            second = NextRandom(first);
            life = life_min + life_scale * second;
            third = NextRandom(second);
            speed = speed_min + speed_scale * third;
            fourth = NextRandom(third);
            bright = bright_min + bright_scale * fourth;
            fifth = NextRandom(fourth);
            dz = fifth * 9.313225746154785e-10f + -1.0f;
            sixth = NextRandom(fifth);
            angle = sixth * 2.925836239953128e-09f + -3.1415927410125732f;
            seed = sixth;
            cosine = cosf(angle);
            sine = SineFromCosine(angle, cosine);
            radial = Sqrt(1.0f - dz * dz);
            dx = cosine * radial;
            dy = sine * radial;
            rate = 1.0f / life;
            particle->rate = rate;
            particle->position.x = x + dx * radius;
            particle->position.y = y + dy * radius;
            particle->position.z = z + dz * radius;
            Set(&particle->velocity, dx * speed, dy * speed, dz * speed);
            particle->left = 1.0f - age * rate;
            particle->color = (alpha << 24) | ((int)(bright * blue) << 16) | ((int)(bright * green) << 8) | (int)(bright * red);
            particle->size = size;
            particle->type = type;
            age += step;
        }
        count -= granted;
    } while (count > 0);
}
