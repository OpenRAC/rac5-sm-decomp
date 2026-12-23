/* RAC5 role
 * Symbol: func_106F00
 * Name: EmitParticles
 * Kind: descriptive
 * Subsystem: Particles / Emission
 * Confidence: high
 * Behavior: Creates the requested number of particles in batches. Each new
 *   particle gets a random angle, size, speed, life and spin within the limits
 *   of the emitter's setup. It stops early when no more particles are granted.
 * Evidence: func_094CF0 returns the first record and writes how many records
 *   it granted, and the count drops by that number. Which effect uses this
 *   emitter is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x106F00; one complete USA placement
 */

/* LEVEL_05.REL:0x106F00 */
typedef struct {
    int material;
    float age;
    float angle;
    float phase;
    float speed;
    float size;
    float spin;
    float life;
} Particle;

typedef struct {
    char pad_00[4];
    float speed_max;
    float speed_min;
    float size_max;
    float size_min;
    float spin_max;
    float spin_min;
    float life_max;
    float life_min;
    char pad_24[4];
    int material;
} Setup;

typedef struct {
    char pad_00[0x14];
    const Setup *setup;
} Emitter;

extern int rand(void);
extern Particle *func_094CF0(int *count, Emitter *emitter, int requested);

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656613e-10f);
}

static __inline__ void Init(Particle *particle, const Setup *setup)
{
    particle->angle = RandomFloat(0.0f, 6.2831855f);
    particle->phase = 0.0f;
    particle->age = 0.0f;
    particle->size = RandomFloat(setup->size_min, setup->size_max);
    particle->speed = RandomFloat(setup->speed_min, setup->speed_max);
    particle->life = RandomFloat(setup->life_min, setup->life_max);
    particle->spin = RandomFloat(setup->spin_min, setup->spin_max);
    particle->material = setup->material;
}

void func_106F00(Emitter *emitter, int count)
{
    const Setup *setup = emitter->setup;

    while (count != 0) {
        int created;
        Particle *first = func_094CF0(&created, emitter, count);
        Particle *particle;
        Particle *end;

        if (created == 0)
            break;
        end = first + created;
        for (particle = first; particle != end; particle++)
            Init(particle, setup);
        count -= created;
    }
}
