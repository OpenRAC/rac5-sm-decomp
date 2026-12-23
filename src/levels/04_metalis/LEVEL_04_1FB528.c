/* RAC5 role
 * Symbol: func_1FB528
 * Name: EmitParticleTrail
 * Kind: descriptive
 * Subsystem: Particles / Emission
 * Confidence: high
 * Behavior: Emits a number of particles that left one point with the same
 *   velocity at evenly spaced times of the current frame. Each particle is
 *   moved ahead by the part of the frame it has already lived, gets the
 *   gravity of the settings added to its vertical speed, starts with a life
 *   reduced by the rate of the settings and keeps a pointer to the settings.
 *   It stops early when no more particles can be reserved.
 * Evidence: func_09A760 is the PAR_Emit function, which reserves a run of
 *   records for a particle system and returns how many it got. The records
 *   have 32 bytes with life, position, settings and velocity. The value of the
 *   one call of rand is not used. The callers were not examined.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1FB528; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1FB528 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x14];
    float gravity;
    float rate;
} Settings;

typedef struct {
    float life;
    Vec3 position;
    Settings *settings;
    Vec3 velocity;
} Particle;

extern int rand(void);
extern void *func_09A760(int *out, int handle, int count);

static __inline__ void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void func_1FB528(int handle, Settings *settings, const Vec3 *origin, const Vec3 *velocity, int count, float phase, float step)
{
    float x;
    float y;
    float z;
    int got;
    Particle *first;
    Particle *particle;
    Particle *end;

    x = origin->x;
    y = origin->y;
    z = origin->z;
    rand();
    while (count > 0) {
        first = func_09A760(&got, handle, count);
        if (got == 0)
            break;
        end = first + got;
        for (particle = first; particle != end; particle++) {
            float vx, vy, vz;
            float px, py, pz;
            float time;

            time = 1.0f - phase;
            vx = velocity->x;
            vy = velocity->y;
            vz = velocity->z;
            phase += step;
            px = x + vx * time;
            py = y + vy * time;
            pz = z + vz * time;
            vy += settings->gravity * time;
            Set(&particle->position, px, py, pz);
            Set(&particle->velocity, vx, vy, vz);
            particle->life = 1.0f - time * settings->rate;
            particle->settings = settings;
        }
        count -= got;
    }
}
