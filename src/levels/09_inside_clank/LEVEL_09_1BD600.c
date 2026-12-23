/* RAC5 role
 * Symbol: func_1BD600
 * Name: UpdateTurnedSprites
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Update callback of a particle group. It counts down the delay of
 *   every particle and, once that is over, its life. A particle whose life is
 *   over is removed: the first one by moving the start of the batch, any other
 *   one by copying the last particle over it. The others move by their
 *   velocity times a step, are pulled against the up direction by their
 *   gravity and turn by a fixed step. The first index and the count of the
 *   batch are stored again.
 * Evidence: The accepted LEVEL_01:0x1D44B0 registers this address with the
 *   tessellation callback at 0x1D5088 for records of 60 bytes, which reads the
 *   same angle, delay, life and size fields; no direct call exists. D_00201A88
 *   is the up direction that other accepted functions use.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1BD600; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x1BD600 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    Vec3 velocity;
    float step;
    float angle;
    float spin;
    float size;
    float gravity;
    float delay;
    float life;
    float fade_rate;
    unsigned int color;
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Batch;

extern Vec3 D_00201A88;

static inline void AddScaled(Vec3 *v, const Vec3 *direction, float scale)
{
    v->x += direction->x * scale;
    v->y += direction->y * scale;
    v->z += direction->z * scale;
}

void func_1BD600(Batch *head)
{
    Batch *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        Particle *first = batch->particles + batch->first;
        Particle *end = first + batch->count;
        Particle *particle = first;

        do {
            particle->delay -= 1.0f;
            if (particle->delay <= 0.0f && (particle->life -= 1.0f) <= 0.0f) {
                if (particle == first) {
                    first++;
                    particle++;
                } else {
                    *particle = *--end;
                }
            } else {
                AddScaled(&particle->position, &particle->velocity, particle->step);
                AddScaled(&particle->velocity, &D_00201A88, -particle->gravity);
                particle->angle += particle->spin;
                particle++;
            }
        } while (particle != end);
        batch->count = end - first;
        batch->first = first - batch->particles;
    }
}
