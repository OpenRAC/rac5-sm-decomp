/* RAC5 role
 * Symbol: func_10DF60
 * Name: UpdateGroundQuads
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Update callback of a particle group. It lowers the alpha of
 *   every particle by its fade step. A particle without alpha left is removed:
 *   the first one by moving the start of the batch, any other one by copying
 *   the last particle over it. The others move by their velocity, have the
 *   horizontal velocity scaled by a drag factor, turn by a stored sine and
 *   cosine and grow by a fixed step. The first index and the count of the
 *   batch are stored again.
 * Evidence: The accepted LEVEL_01:0x10B8A8 registers this address with the
 *   draw callback at 0x10B0D0 for records of 64 bytes; no direct call exists.
 *   The draw callback reads the same size, alpha, cosine and sine fields.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x10DF60; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x10DF60 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    Vec3 velocity;
    float size;
    float alpha;
    float fade;
    float cosine;
    float sine;
    float turnSine;
    float turnCosine;
    float growth;
    float drag;
    unsigned int color;
} Particle;

typedef struct Block {
    struct Block *prev;
    struct Block *next;
    Particle *particles;
    unsigned short start;
    unsigned short count;
} Block;

static __inline__ void Add(Vec3 *r, const Vec3 *v)
{
    r->x += v->x;
    r->y += v->y;
    r->z += v->z;
}

void func_10DF60(Block *head)
{
    Block *block;

    for (block = head->next; block != head; block = block->next) {
        Particle *first = block->particles + block->start;
        Particle *end = first + block->count;
        Particle *particle = first;

        do {
            particle->alpha -= particle->fade;
            if (particle->alpha <= 0.0f) {
                if (particle == first) {
                    first++;
                    particle++;
                } else {
                    *particle = *--end;
                }
            } else {
                float cosine = particle->cosine;
                float sine = particle->sine;
                float turnSine = particle->turnSine;
                float turnCosine = particle->turnCosine;

                Add(&particle->position, &particle->velocity);
                particle->velocity.x *= particle->drag;
                particle->velocity.z *= particle->drag;
                particle->cosine = turnCosine * cosine - turnSine * sine;
                particle->sine = turnCosine * sine + turnSine * cosine;
                particle->size += particle->growth;
                particle++;
            }
        } while (particle != end);
        block->count = end - first;
        block->start = first - block->particles;
    }
}
