/* RAC5 role
 * Symbol: func_1A7398
 * Name: UpdateMushroomCloud
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Frame update of the mushroom cloud particles in all blocks of a
 *   list. Each particle loses life and is replaced by the last one when it is
 *   over. A rising particle gains upward speed up to a limit and fades out in
 *   its last 0.4 of life. A particle of kind 1 is accelerated by a setting of
 *   the cloud, takes its remaining life as alpha, and is removed when it
 *   passes the height of the cloud. The position then moves by the velocity,
 *   and the block stores the new count.
 * Evidence: LEVEL_16:0x15E168 registers the same function,
 *   LEVEL_16:0x15E290, as update callback of the two mushroom cloud particle
 *   groups. The meaning of the byte set in the cloud record for every live
 *   particle is not established.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x1A88D0
 */

/* LEVEL_03.REL:0x1A88D0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x64];
    float lift;
} Settings;

typedef struct {
    char pad00[0x10];
    float height;
    char pad14[4];
    Settings *settings;
    char pad1C[0xC];
    unsigned char active;
} Cloud;

typedef struct {
    Vec3 position;
    Vec3 velocity;
    float life;
    float step;
    float fade;
    float alpha;
    char pad28[0x14];
    float depth;
    int kind;
    Cloud *cloud;
} Particle;

typedef struct Block {
    struct Block *previous;
    struct Block *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Block;

static inline const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static inline const float *Max(const float *a, const float *b)
{
    return *a > *b ? a : b;
}

static inline void Accelerate(float *value, float step)
{
    float limit;

    *value += step;
    limit = 0.008f;
    *value = *Min(value, &limit);
}

static inline void Decrease(float *value, float step)
{
    float limit;

    *value -= step;
    limit = 0.0f;
    *value = *Max(&limit, value);
}

void func_1A7398(Block *head)
{
    Block *block;

    for (block = head->next; block != head; block = block->next) {
        Particle *first = block->particles + block->first;
        Particle *end = first + block->count;
        Particle *particle = first;

        do {
            particle->life -= particle->step;
            if (particle->life < 0.0f) {
                end--;
                *particle = *end;
                continue;
            }
            particle->cloud->active = 1;
            if (particle->kind == 0) {
                Accelerate(&particle->velocity.y, (0.00044444451f * STEP * STEP));
                if (particle->life < 0.4f) {
                    Decrease(&particle->alpha, particle->fade);
                }
            } else if (particle->kind == 1) {
                if (particle->cloud->height - particle->depth < particle->position.y) {
                    end--;
                    *particle = *end;
                    continue;
                }
                particle->velocity.y += particle->cloud->settings->lift;
                particle->alpha = particle->life;
            }
            particle->position.x += particle->velocity.x;
            particle->position.y += particle->velocity.y;
            particle->position.z += particle->velocity.z;
            particle++;
        } while (particle != end);
        block->count = end - first;
    }
}
