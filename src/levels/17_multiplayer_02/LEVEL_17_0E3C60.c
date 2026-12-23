/* RAC5 role
 * Symbol: func_0E3C60
 * Name: UpdateFallingStreaks
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Update callback of a particle group. Every live particle loses
 *   one time step, its vertical speed is lowered by the gravity of its
 *   settings and it moves by its velocity. A particle whose time is below zero
 *   is removed: the first one by moving the start of the batch, any other one
 *   by copying the last particle over it. The first index and the count of the
 *   batch are stored again.
 * Evidence: The accepted LEVEL_01:0x0FCB00 registers this address with the
 *   draw callback at 0x0FBD88 for records of 44 bytes; no direct call exists.
 *   Which effect owns the streaks is not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0E3C60; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0E3C60 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x20];
    float gravity;
} Config;

typedef struct {
    float time;
    float time_step;
    Vec3 position;
    Vec3 velocity;
    char pad_20[0x08];
    Config *config;
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Batch;

static inline void Add(Vec3 *v, float x, float y, float z)
{
    v->x += x;
    v->y += y;
    v->z += z;
}

void func_0E3C60(Batch *head)
{
    Batch *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        Particle *first = batch->particles + batch->first;
        Particle *particle = first;
        Particle *end = first + batch->count;

        do {
            if (particle->time < 0.0f) {
                if (particle == first) {
                    first++;
                    particle++;
                } else {
                    *particle = *--end;
                }
            } else {
                particle->time -= particle->time_step;
                particle->velocity.y -= particle->config->gravity;
                Add(&particle->position, particle->velocity.x, particle->velocity.y, particle->velocity.z);
                particle++;
            }
        } while (particle != end);
        batch->count = end - first;
        batch->first = first - batch->particles;
    }
}
