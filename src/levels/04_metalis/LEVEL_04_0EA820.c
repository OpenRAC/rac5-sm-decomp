/* RAC5 role
 * Symbol: func_0EA820
 * Name: UpdateDampedSprites
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Update callback of a particle group. Every live particle loses
 *   one time step, its velocity is scaled by a drag factor and lowered by its
 *   gravity, and it moves by the new velocity. A particle whose time is below
 *   zero is removed: the first one by moving the start of the batch, any other
 *   one by copying the last particle over it. The first index and the count of
 *   the batch are stored again.
 * Evidence: The accepted LEVEL_01:0x0E57D0 registers this address with the
 *   draw callback at 0x0E50D8 for records of 64 bytes; no direct call exists.
 *   The fields after the velocity belong to the drawing and are not read here.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0EA820; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0EA820 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float time;
    float time_step;
    Vec3 position;
    Vec3 velocity;
    char pad_20[0x0C];
    float gravity;
    float drag;
    char pad_34[0x0C];
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Batch;

void func_0EA820(Batch *head)
{
    Batch *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        Particle *first = batch->particles + batch->first;
        Particle *end = first + batch->count;
        Particle *particle = first;

        do {
            if (particle->time < 0.0f) {
                if (particle == first) {
                    first++;
                    particle++;
                } else {
                    *particle = *--end;
                }
            } else {
                float velocity_x = particle->drag * particle->velocity.x;
                float velocity_y = particle->drag * particle->velocity.y - particle->gravity;
                float velocity_z = particle->drag * particle->velocity.z;
                float x = particle->position.x + velocity_x;
                float y = particle->position.y + velocity_y;
                float z = particle->position.z + velocity_z;

                particle->time -= particle->time_step;
                particle->velocity.x = velocity_x;
                particle->velocity.y = velocity_y;
                particle->velocity.z = velocity_z;
                particle->position.x = x;
                particle->position.y = y;
                particle->position.z = z;
                particle++;
            }
        } while (particle != end);
        batch->count = end - first;
        batch->first = first - batch->particles;
    }
}
