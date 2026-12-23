/* RAC5 role
 * Symbol: func_1F6DC0
 * Name: EmitSpinningParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Emits the wanted number of particles that move away from a point
 *   with one velocity. Every particle draws a lifetime, a size, a start angle,
 *   a spin and the sign of the spin from the ranges of the settings, starts at
 *   the place it would have reached for its sub-frame age and stores the
 *   cosine and sine of both angles. The age counter grows by a fixed step from
 *   one particle to the next.
 * Evidence: func_099608 is the PAR_Emit body of this module and returns room
 *   for 0x34-byte records. The seed is stepped with the shared random
 *   generator constants 127773, 16807 and 2836, and the angle is scaled to two
 *   pi. The update that reads the records is not described, so the field names
 *   are inferred from the way each value is computed.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1F6DC0; one complete USA placement
 */

/* LEVEL_07.REL:0x1F6DC0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float life_min;
    float life_max;
    float size_min;
    float size_max;
    char pad10[0x10];
    float spin_min;
    float spin_max;
    float life_scale;
    float size_scale;
    char pad30[0xC];
    float spin_scale;
} Settings;

typedef struct {
    float age;
    Vec3 position;
    Settings *settings;
    float rate;
    Vec3 velocity;
    float axis_x;
    float axis_y;
    float spin_cosine;
    float spin_sine;
} Particle;

extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);
extern float fabsf(float value);
extern float floorf(float value);
extern Particle *func_099608(int *count, int emitter, int wanted);

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ float NextSeed(float seed)
{
    float k = (float)(int)(seed * 7.826379e-06f);

    return fabsf((seed - k * 127773.0f) * 16807.0f - k * 2836.0f);
}

static __inline__ float SinFromCos(float angle, float cosine)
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

void func_1F6DC0(int emitter, Settings *settings, Vec3 *position, Vec3 *velocity, int wanted, float start, float step)
{
    float life_min = settings->life_min;
    float life_scale = settings->life_scale;
    float size_min = settings->size_min;
    float size_scale = settings->size_scale;
    float spin_min = settings->spin_min;
    float spin_scale = settings->spin_scale;
    float x = position->x;
    float y = position->y;
    float z = position->z;
    float phase = start;
    float seed = rand();

    while (wanted > 0) {
        int count;
        Particle *list = func_099608(&count, emitter, wanted);
        Particle *particle;
        Particle *end;

        if (count == 0) {
            break;
        }
        end = list + count;
        for (particle = list; particle != end; particle++) {
            float elapsed;
            float life;
            float rate;
            float size;
            float angle;
            float spin;
            float vx, vy, vz;
            float px, py, pz;
            float cosine;
            float sine;
            float spin_cosine;
            float spin_sine;

            seed = NextSeed(seed);
            life = life_min + life_scale * seed;
            rate = 1.0f / life;
            particle->rate = rate;
            elapsed = 1.0f - phase;
            vx = velocity->x;
            vy = velocity->y;
            vz = velocity->z;
            px = x + vx * elapsed;
            py = y + vy * elapsed;
            pz = z + vz * elapsed;
            seed = NextSeed(seed);
            size = size_min + size_scale * seed;
            seed = NextSeed(seed);
            angle = seed * 2.9258362e-09f + -3.1415927f;
            seed = NextSeed(seed);
            spin = spin_min + spin_scale * seed;
            seed = NextSeed(seed);
            spin *= 1.0f - 2.0f * floorf(seed * 4.656613e-10f + 0.5f);
            cosine = cosf(angle);
            sine = SinFromCos(angle, cosine);
            spin_cosine = cosf(spin);
            spin_sine = SinFromCos(spin, spin_cosine);
            particle->spin_cosine = spin_cosine;
            particle->spin_sine = spin_sine;
            particle->axis_x = cosine * size;
            particle->axis_y = sine * size;
            Set(&particle->position, px, py, pz);
            Set(&particle->velocity, vx, vy, vz);
            particle->age = 1.0f - elapsed * rate;
            particle->settings = settings;
            phase += step;
        }
        wanted -= count;
    }
}
