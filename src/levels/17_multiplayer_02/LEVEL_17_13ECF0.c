/* RAC5 role
 * Symbol: func_13ECF0
 * Name: UpdateStretchedParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Update callback of a particle system. For each particle of a
 *   list of blocks it lowers the life by its rate, lowers the vertical speed
 *   by the gravity of its settings and adds the velocity to the position. A
 *   particle whose life is below zero is replaced by the last one of its
 *   block, and the count of the block is stored again.
 * Evidence: No direct call exists: LEVEL_16:0x144770 registers this address
 *   together with the vertex callback LEVEL_16:0x143420 and a record size of
 *   48 bytes, and that callback reads the same particle fields.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x13ECF0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x13ECF0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x20];
    float gravity;
    float stretch;
} Settings;

typedef struct {
    float life;
    float rate;
    Vec3 position;
    Vec3 velocity;
    unsigned int color;
    float size;
    Settings *settings;
    void *transform;
} Particle;

typedef struct Block {
    struct Block *previous;
    struct Block *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Block;

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Fall(Vec3 *v, float gravity)
{
    v->y -= gravity;
}

void func_13ECF0(Block *group)
{
    Block *block;

    for (block = group->next; block != group; block = block->next) {
        Particle *first = block->particles + block->first;
        Particle *particle = first;
        Particle *end = particle + block->count;

        do {
            if (particle->life < 0.0f) {
                end--;
                *particle = *end;
            } else {
                particle->life -= particle->rate;
                Fall(&particle->velocity, particle->settings->gravity);
                Add(&particle->position, &particle->position, &particle->velocity);
                particle++;
            }
        } while (particle != end);
        block->count = end - first;
    }
}
