/* RAC5 role
 * Symbol: func_0EBAE8
 * Name: EmitParticlesFromSettings
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Requests particle records from the cache with func_097658 until
 *   the wanted number is reached or no record is granted, and starts each one.
 *   A particle gets a random speed inside a box, the start position of the
 *   emitter, a random life time and two random values between minus and plus
 *   the spin of the emitter. The last two parameters are not read. Returns
 *   nothing.
 * Evidence: The accepted fire update at LEVEL_01:0x171E48 calls this
 *   function with a handle, a settings record, a count and two time values to
 *   emit smoke. func_097658 returns the first record and writes the granted
 *   count. The names of the life and spin fields are inferences.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0EBAE8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0EBAE8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 position;
    float life_low;
    float life_high;
    float spin;
    Vec3 speed_low;
    Vec3 speed_high;
} Emitter;

typedef struct {
    float life;
    Vec3 position;
    Vec3 speed;
    float angle;
    float spin;
} Particle;

extern int rand(void);
extern Particle *func_097658(int *granted, int handle, int wanted);

static inline float Random(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * Random();
}

static inline void Start(Particle *particle, const Emitter *emitter)
{
    particle->speed.x = RandomRange(emitter->speed_low.x, emitter->speed_high.x);
    particle->speed.y = RandomRange(emitter->speed_low.y, emitter->speed_high.y);
    particle->speed.z = RandomRange(emitter->speed_low.z, emitter->speed_high.z);
    particle->position.x = emitter->position.x;
    particle->position.y = emitter->position.y;
    particle->position.z = emitter->position.z;
    particle->life = RandomRange(emitter->life_low, emitter->life_high);
    particle->angle = RandomRange(-emitter->spin, emitter->spin);
    particle->spin = RandomRange(-emitter->spin, emitter->spin);
}

void func_0EBAE8(int handle, const Emitter *emitter, int count, float first, float step)
{
    while (count > 0) {
        int granted;
        Particle *start = func_097658(&granted, handle, count);
        Particle *particle;
        Particle *end;

        if (granted == 0) {
            break;
        }
        end = start + granted;
        for (particle = start; particle != end; particle++) {
            Start(particle, emitter);
        }
        count -= granted;
    }
}
