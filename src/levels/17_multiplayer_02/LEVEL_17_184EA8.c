/* RAC5 role
 * Symbol: func_184EA8
 * Name: EmitDiscParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Emits the wanted number of particles from an emitter record. It
 *   asks func_088C08 for blocks of particles until all are granted or none is
 *   left, and advances one random value four times per particle to choose a
 *   squared radius, an angle, a life and a size. Each particle receives its
 *   rate and starting phase, a position on the disc spanned by the emitter's
 *   two axes, both axes scaled by the size, the settings, the owner and the
 *   texture rectangle. The time value grows by the given step for each
 *   particle. Returns nothing.
 * Evidence: func_088C08 is named PAR_Emit, and the square root of a value
 *   taken between two bounds multiplied by a cosine and a sine gives a point
 *   on a disc. The callers fill the same record and ask for one particle. The
 *   names of the settings fields are inferred from the arithmetic.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x184EA8; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x184EA8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float life;
    float pad04;
    float size;
    char pad0C[0x0C];
    float life_range;
    float size_range;
} Settings;

typedef struct {
    float pad00[2];
    float area;
    float area_range;
} Disc;

typedef struct {
    float left, top, right, bottom;
} Rect;

typedef struct {
    const Settings *settings;
    const Disc *disc;
    const Vec3 *center;
    const Vec3 *right;
    const Vec3 *up;
    void *owner;
    Rect texture;
} Emitter;

typedef struct {
    float phase;
    float rate;
    const Settings *settings;
    int state;
    Vec3 position;
    Vec3 right;
    Vec3 up;
    void *owner;
    Rect texture;
} Particle;

extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);
extern float fabsf(float value);
extern Particle *func_088C08(int *granted, int group, int wanted);

static __inline__ float NextRandom(float value)
{
    float quotient = (float)(int)(value * 7.826379260222893e-06f);

    return fabsf((value - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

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

static __inline__ void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void func_184EA8(void *group, const Emitter *emitter, float time, float step, int count)
{
    const Settings *settings = emitter->settings;
    void *owner = emitter->owner;
    float area = emitter->disc->area;
    float area_range = emitter->disc->area_range;
    float life = settings->life;
    float life_range = settings->life_range;
    float size = settings->size;
    float size_range = settings->size_range;
    float center_x = emitter->center->x;
    float center_y = emitter->center->y;
    float center_z = emitter->center->z;
    float right_x = emitter->right->x;
    float right_y = emitter->right->y;
    float right_z = emitter->right->z;
    float up_x = emitter->up->x;
    float up_y = emitter->up->y;
    float up_z = emitter->up->z;
    float random = (float)rand();

    while (count > 0) {
        int granted;
        Particle *first = func_088C08(&granted, (int)group, count);
        Particle *particle;
        Particle *end;

        if (granted == 0)
            break;
        end = first + granted;
        for (particle = first; particle != end; particle++) {
            float first_random;
            float second_random;
            float third_random;
            float square;
            float angle;
            float duration;
            float scale;
            float cosine;
            float sine;
            float rate;
            float radius;

            first_random = NextRandom(random);
            square = area + area_range * first_random;
            second_random = NextRandom(first_random);
            angle = -3.1415927f + 2.9258362e-09f * second_random;
            third_random = NextRandom(second_random);
            duration = life + life_range * third_random;
            random = NextRandom(third_random);
            scale = size + size_range * random;
            cosine = cosf(angle);
            sine = SineFromCosine(angle, cosine);
            rate = 1.0f / duration;
            radius = Sqrt(square);
            particle->rate = rate;
            particle->settings = settings;
            particle->state = 0;
            particle->owner = owner;
            particle->phase = 1.0f - (1.0f - time) * rate;
            particle->texture.left = emitter->texture.left;
            particle->texture.top = emitter->texture.top;
            particle->texture.right = emitter->texture.right;
            particle->texture.bottom = emitter->texture.bottom;
            particle->position.x = center_x + (cosine * right_x + sine * up_x) * radius;
            particle->position.y = center_y + (cosine * right_y + sine * up_y) * radius;
            particle->position.z = center_z + (cosine * right_z + sine * up_z) * radius;
            Set(&particle->right, scale * right_x, scale * right_y, scale * right_z);
            Set(&particle->up, scale * up_x, scale * up_y, scale * up_z);
            time += step;
        }
        count -= granted;
    }
}
