/* RAC5 role
 * Symbol: func_06C600
 * Name: AgeSwirlParticles
 * Kind: descriptive
 * Subsystem: Multiplayer / Character particles
 * Confidence: high
 * Behavior: Update callback of the particles that swirl up around a
 *   character. It raises the age of every particle by its rate. Above the age
 *   1 it sets bit 2 in the flags of the owner and gives the particle a fixed
 *   rate of 1/15 per frame; above the age 2 the particle is removed from its
 *   block. The new start and count of the block are stored.
 * Evidence: No direct call exists; LEVEL_16:0x06E3A0 registers this address
 *   together with the accepted draw callback LEVEL_16:0x06C768, whose 56-byte
 *   record starts with the owner, the age and the rate. What the owner does
 *   with the bit in its flags at 0x968 is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x06C600; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x06C600 */
typedef struct {
    char pad000[0x968];
    unsigned long flags;
} Owner;

typedef struct {
    Owner *owner;
    float time;
    float rate;
    char pad0C[0x2C];
} Particle;

typedef struct Block {
    struct Block *previous;
    struct Block *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Block;

void func_06C600(Block *head)
{
    Block *block;

    for (block = head->next; block != head; block = block->next) {
        Particle *first = block->particles + block->first;
        Particle *end = first + block->count;
        Particle *particle = first;

        do {
            particle->time += particle->rate;
            if (particle->time > 1.0f) {
                particle->owner->flags |= 4;
                if (particle->time > 2.0f) {
                    if (particle == first) {
                        first++;
                        particle++;
                    } else {
                        end--;
                        *particle = *end;
                    }
                    continue;
                }
                particle->rate = 0.06666667f;
            }
            particle++;
        } while (particle != end);
        block->count = end - first;
        block->first = first - block->particles;
    }
}
