/* RAC5 role
 * Symbol: func_1E2CC8
 * Name: AgeMovingSprites
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Update callback of the moving sprites. It removes the particles
 *   whose time has reached 1. For the others it adds the rate to the time, not
 *   above 1, and lowers the rate by its drag, not below 0.0001, so that a
 *   sprite slows down on its way. The new start and count are stored in the
 *   block.
 * Evidence: No direct call exists; LEVEL_01:0x1D4450 registers this address
 *   together with the accepted draw callback LEVEL_01:0x1D46A0 for particles
 *   of 60 bytes. That callback places each sprite between two points at the
 *   fraction given by the time at 0x34; the two floats at 0x18 and 0x1C are
 *   only used here.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1E2CC8; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1E2CC8 */
typedef struct {
    char pad00[0x18];
    float rate;
    float drag;
    char pad20[0x14];
    float time;
    char pad38[4];
} Particle;

typedef struct Block {
    struct Block *previous;
    struct Block *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Block;

static inline const float *Max(const float *a, const float *b)
{
    return *a > *b ? a : b;
}

static inline void LimitAbove(float *value, const float *limit)
{
    if (*value > *limit) {
        *value = *limit;
    }
}

static inline void Increase(float *value, float step)
{
    float limit = 1.0f;

    *value += step;
    LimitAbove(value, &limit);
}

static inline void Decrease(float *value, float step)
{
    float limit;

    *value -= step;
    limit = 0.0001f;
    *value = *Max(value, &limit);
}

void func_1E2CC8(Block *head)
{
    Block *block;

    for (block = head->next; block != head; block = block->next) {
        Particle *first = block->particles + block->first;
        Particle *end = first + block->count;
        Particle *particle = first;

        do {
            if (particle->time >= 1.0f) {
                if (particle == first) {
                    first++;
                    particle++;
                } else {
                    end--;
                    *particle = *end;
                }
            } else {
                Increase(&particle->time, particle->rate);
                Decrease(&particle->rate, particle->drag);
                particle++;
            }
        } while (particle != end);
        block->count = end - first;
        block->first = first - block->particles;
    }
}
