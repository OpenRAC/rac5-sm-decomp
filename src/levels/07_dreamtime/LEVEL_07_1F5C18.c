/* RAC5 role
 * Symbol: func_1F5C18
 * Name: EmitTiltedParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Emits the requested number of particles at one point in batches
 *   as large as the stream grants, and stops when it grants none. Each
 *   particle starts moved along the given velocity by its remaining phase, and
 *   gets that velocity, a random drift speed in a random direction, and the
 *   cosine and sine of a random tilt angle with a random sign. The phase grows
 *   by one step for each particle.
 * Evidence: func_099608 is PAR_Emit, the random numbers come from a 16807
 *   minimal generator seeded once with rand, and the ranges are read from the
 *   profile. Its only direct caller uses it for the particles that fly off an
 *   object. How the drawing code uses drift and tilt is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1F5C18; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1F5C18 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Profile {
    char pad_00[4];
    float drift_min;
    char pad_08[0x14];
    float tilt_min;
    char pad_20[8];
    float rate;
    float drift_scale;
    char pad_30[0x10];
    float tilt_scale;
} Profile;

typedef struct Particle {
    float left;
    Vec3 position;
    Profile *profile;
    Vec3 velocity;
    float drift_x;
    float drift_y;
    float tilt_cosine;
    float tilt_sine;
} Particle;

extern int rand(void);
extern float floorf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern Particle *func_099608(int *granted, int emitter, int count);

static inline float NextRandom(float seed)
{
    float quotient = (float)(int)(seed * 7.826379260222893e-06f);

    return __builtin_fabsf((seed - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static inline void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void func_1F5C18(int emitter, Profile *profile, const Vec3 *position, const Vec4 *velocity, int count, float time, float step)
{
    float drift_min = profile->drift_min;
    float drift_scale = profile->drift_scale;
    float tilt_min = profile->tilt_min;
    float tilt_scale = profile->tilt_scale;
    float x = position->x;
    float y = position->y;
    float z = position->z;
    float phase = time;
    float seed = (float)rand();

    while (count > 0) {
        int granted;
        Particle *list = func_099608(&granted, emitter, count);
        Particle *particle;
        Particle *end;

        if (granted == 0)
            break;
        end = list + granted;
        for (particle = list; particle != end; particle++) {
            float age = 1.0f - phase;
            float vx = velocity->x;
            float vy = velocity->y;
            float vz = velocity->z;
            float px = x + vx * age;
            float py = y + vy * age;
            float pz = z + vz * age;
            float drift;
            float angle;
            float tilt;
            float cosine;
            float sine;
            float tilt_cosine;
            float tilt_sine;

            seed = NextRandom(seed);
            drift = drift_min + drift_scale * seed;
            seed = NextRandom(seed);
            angle = seed * 2.925836239953128e-09f + -3.1415927410125732f;
            seed = NextRandom(seed);
            tilt = tilt_min + tilt_scale * seed;
            seed = NextRandom(seed);
            tilt *= 1.0f - 2.0f * floorf(seed * 4.656612873077393e-10f + 0.5f);
            cosine = cosf(angle);
            sine = SineFromCosine(angle, cosine);
            tilt_cosine = cosf(tilt);
            tilt_sine = SineFromCosine(tilt, tilt_cosine);
            particle->drift_x = cosine * drift;
            particle->drift_y = sine * drift;
            particle->tilt_cosine = tilt_cosine;
            particle->tilt_sine = tilt_sine;
            Set(&particle->position, px, py, pz);
            Set(&particle->velocity, vx, vy, vz);
            particle->left = 1.0f - age * profile->rate;
            particle->profile = profile;
            phase += step;
        }
        count -= granted;
    }
}
