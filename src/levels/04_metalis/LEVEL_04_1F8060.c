/* RAC5 role
 * Symbol: func_1F8060
 * Name: EmitDecalParticles
 * Kind: descriptive
 * Subsystem: Effects / Decal
 * Confidence: high
 * Behavior: Emits the requested number of flat particles on a disc. For each
 *   one it draws four random numbers: the squared distance from the center,
 *   the angle, the lifetime and the size. It places the particle on the plane
 *   of the two axes, stores both axes scaled by the size, stores the remaining
 *   life from its age and ties it to the given object. The age grows by a
 *   fixed step from one particle to the next.
 * Evidence: rand gives the seed and the generator is the one of the other
 *   particle emitters. func_09A760 grants the particle records. The accepted
 *   callers at LEVEL_01:0x1DD0A8 and LEVEL_01:0x1D1690 build the record from a
 *   hit position, two axes and the object that was hit.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1F8060; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1F8060 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float life_min;
    char pad_04[4];
    float size_min;
    char pad_0C[0xC];
    float life_scale;
    float size_scale;
} ParticleType;

typedef struct {
    char pad_00[8];
    float square_min;
    float square_scale;
} Disc;

typedef struct {
    ParticleType *type;
    Disc *disc;
    Vec3 *center;
    Vec3 *right;
    Vec3 *up;
    void *object;
} Emitter;

typedef struct {
    float left;
    float rate;
    ParticleType *type;
    int word_0C;
    Vec3 position;
    Vec3 right;
    Vec3 up;
    void *object;
} Particle;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Particle *func_09A760(int *granted, int system, int count);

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

void func_1F8060(int system, Emitter *emitter, int count, float time, float step)
{
    ParticleType *type = emitter->type;
    float square_min = emitter->disc->square_min;
    float square_scale = emitter->disc->square_scale;
    float life_min = type->life_min;
    float life_scale = type->life_scale;
    float size_min = type->size_min;
    float size_scale = type->size_scale;
    float x = emitter->center->x;
    float y = emitter->center->y;
    float z = emitter->center->z;
    float right_x = emitter->right->x;
    float right_y = emitter->right->y;
    float right_z = emitter->right->z;
    float up_x = emitter->up->x;
    float up_y = emitter->up->y;
    float up_z = emitter->up->z;
    void *object = emitter->object;
    float age = time;
    float seed = (float)rand();
    int granted;

    while (count > 0) {
        Particle *first = func_09A760(&granted, system, count);
        Particle *particle;
        Particle *end;

        if (granted == 0)
            break;
        end = first + granted;
        for (particle = first; particle != end; particle++) {
            float square, angle, life, size;
            float cosine, sine, radius, rate, left;
            float px, py, pz;
            float rx, ry, rz;
            float ux, uy, uz;
            float random1 = NextRandom(seed);
            float random2;
            float random3;

            square = square_min + square_scale * random1;
            random2 = NextRandom(random1);
            angle = random2 * 2.925836239953128e-09f + -3.1415927410125732f;
            random3 = NextRandom(random2);
            life = life_min + life_scale * random3;
            seed = NextRandom(random3);
            size = size_min + size_scale * seed;
            cosine = cosf(angle);
            sine = SineFromCosine(angle, cosine);
            rate = 1.0f / life;
            radius = Sqrt(square);
            px = x + (cosine * right_x + sine * up_x) * radius;
            py = y + (cosine * right_y + sine * up_y) * radius;
            pz = z + (cosine * right_z + sine * up_z) * radius;
            left = 1.0f - (1.0f - age) * rate;
            rx = size * right_x;
            ry = size * right_y;
            rz = size * right_z;
            ux = size * up_x;
            uy = size * up_y;
            uz = size * up_z;
            particle->left = left;
            particle->rate = rate;
            particle->type = type;
            particle->word_0C = 0;
            Set(&particle->position, px, py, pz);
            Set(&particle->right, rx, ry, rz);
            Set(&particle->up, ux, uy, uz);
            particle->object = object;
            age += step;
        }
        count -= granted;
    }
}
