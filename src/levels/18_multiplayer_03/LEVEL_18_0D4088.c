/* RAC5 role
 * Symbol: func_0D4088
 * Name: AgeFadingSprites
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Update callback of a particle effect. Every particle of every
 *   block of the list loses its step from its time. A particle whose time is
 *   already below zero is removed: the first one by moving the start of the
 *   block, any other one by copying the last one over it. The new start and
 *   count are stored in the block.
 * Evidence: No direct call exists; LEVEL_01:0x0E6188 registers this address
 *   together with the accepted draw callback LEVEL_01:0x0E5B20 for particles
 *   of 44 bytes, the stride used here. The two fields are the time and the
 *   step of that record. Which effect uses the system is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0D4088; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0D4088 */
typedef struct {
    float life;
    float rate;
    char pad08[0x24];
} Particle;

typedef struct Block {
    struct Block *previous;
    struct Block *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Block;

void func_0D4088(Block *head)
{
    Block *block;

    for (block = head->next; block != head; block = block->next) {
        Particle *first = block->particles + block->first;
        Particle *end = first + block->count;
        Particle *particle = first;

        do {
            if (particle->life < 0.0f) {
                if (particle == first) {
                    first++;
                    particle = first;
                } else {
                    end--;
                    *particle = *end;
                }
            } else {
                particle->life -= particle->rate;
                particle++;
            }
        } while (particle != end);
        block->count = end - first;
        block->first = first - block->particles;
    }
}
