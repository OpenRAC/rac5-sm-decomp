/* RAC5 role
 * Symbol: func_0CD318
 * Name: UpdateEnvelopeSprites
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Update callback of a particle group. It walks the ring of
 *   batches and lowers the time of every particle by the rate of its envelope.
 *   A particle whose time is below zero is removed: the first one by moving
 *   the start of the batch, any other one by copying the last particle over
 *   it. The first index and the count of the batch are stored again.
 * Evidence: The accepted LEVEL_01:0x0FE850 registers this address together
 *   with the draw callback at 0x0FE170 for records of 20 bytes; no direct call
 *   exists. The envelope field at 0x1C is the inverse duration that the draw
 *   callback leaves unread. The same family of functions has names like
 *   UpdateOnly in OpenRAC/rac-sac-decomp.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0CD318, LEVEL_21.REL + 0x0CD318; 19
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0CD318 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x1C];
    float rate;
} Envelope;

typedef struct {
    float time;
    Vec3 position;
    Envelope *envelope;
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Batch;

void func_0CD318(Batch *head)
{
    Batch *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        Particle *first = batch->particles + batch->first;
        Particle *end = first + batch->count;
        Particle *particle = first;

        do {
            if (particle->time < 0.0f) {
                if (first == particle) {
                    first++;
                    particle++;
                } else {
                    *particle = *--end;
                }
            } else {
                particle->time -= particle->envelope->rate;
                particle++;
            }
        } while (particle != end);
        batch->count = end - first;
        batch->first = first - batch->particles;
    }
}
