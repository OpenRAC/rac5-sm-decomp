/* RAC5 role
 * Symbol: func_0CDB20
 * Name: UpdateEnvelopeQuads
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Update callback of a particle group. It walks the ring of
 *   batches and lowers the time of every particle by the rate of its envelope.
 *   A particle whose time is below zero is removed: the first one by moving
 *   the start of the batch, any other one by copying the last particle over
 *   it. The first index and the count of the batch are stored again.
 * Evidence: The accepted LEVEL_15:0x0CE3E0 registers this address with the
 *   draw callback LEVEL_15:0x0CDC48 for records of 56 bytes; no direct call
 *   exists. It is the function of LEVEL_01:0x0FE090 with a larger record.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0CDB20, LEVEL_21.REL + 0x0CDB20; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0CDB20 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x1C];
    float rate;
} Envelope;

typedef struct {
    float time;
    char pad_04[0x30];
    Envelope *envelope;
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Batch;

void func_0CDB20(Batch *head)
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
                particle->time -= particle->envelope->rate;
                particle++;
            }
        } while (particle != end);
        batch->count = end - first;
        batch->first = first - batch->particles;
    }
}
