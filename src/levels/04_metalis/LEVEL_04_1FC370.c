/* RAC5 role
 * Symbol: func_1FC370
 * Name: EmitTurnedParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Emits the requested number of particles at one point in batches
 *   as large as the stream grants, and stops when it grants none. Each
 *   particle gets the position, the cosine and sine of a random turn, and
 *   those of a random tilt angle from the range of the profile with a random
 *   sign. The remaining life is reduced by the phase of the particle, which
 *   grows by one step for each one.
 * Evidence: func_09A760 is PAR_Emit and the random numbers come from a 16807
 *   minimal generator seeded once with rand. LEVEL_01:0x1CAC80 uses it next to
 *   LEVEL_01:0x1E52A0, which emits particles with a velocity in the same way.
 *   How the drawing code uses the turn and the tilt is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1FC370; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1FC370 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Profile {
    char pad_00[0x14];
    float tilt_min;
    char pad_18[4];
    float rate;
    char pad_20[0x10];
    float tilt_scale;
} Profile;

typedef struct Particle {
    float left;
    Vec3 position;
    Profile *profile;
    float turn_cosine;
    float turn_sine;
    float tilt_cosine;
    float tilt_sine;
} Particle;

extern int rand(void);
extern float floorf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern Particle *func_09A760(int *granted, int emitter, int count);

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

void func_1FC370(int emitter, Profile *profile, const Vec3 *position, int count, float time, float step)
{
    float tilt_min = profile->tilt_min;
    float tilt_scale = profile->tilt_scale;
    float x = position->x;
    float y = position->y;
    float z = position->z;
    float phase = time;
    float seed = (float)rand();

    while (count > 0) {
        int granted;
        Particle *list = func_09A760(&granted, emitter, count);
        Particle *particle;
        Particle *end;

        if (granted == 0)
            break;
        end = list + granted;
        for (particle = list; particle != end; particle++) {
            float age = 1.0f - phase;
            float turn;
            float tilt;
            float turn_cosine;
            float turn_sine;
            float tilt_cosine;
            float tilt_sine;

            seed = NextRandom(seed);
            turn = seed * 2.925836239953128e-09f + -3.1415927410125732f;
            seed = NextRandom(seed);
            tilt = tilt_min + tilt_scale * seed;
            seed = NextRandom(seed);
            tilt *= 1.0f - 2.0f * floorf(seed * 4.656612873077393e-10f + 0.5f);
            turn_cosine = cosf(turn);
            turn_sine = SineFromCosine(turn, turn_cosine);
            tilt_cosine = cosf(tilt);
            tilt_sine = SineFromCosine(tilt, tilt_cosine);
            particle->turn_cosine = turn_cosine;
            particle->turn_sine = turn_sine;
            particle->tilt_cosine = tilt_cosine;
            particle->tilt_sine = tilt_sine;
            Set(&particle->position, x, y, z);
            particle->left = 1.0f - age * profile->rate;
            particle->profile = profile;
            phase += step;
        }
        count -= granted;
    }
}
