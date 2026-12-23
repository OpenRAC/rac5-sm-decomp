/* RAC5 role
 * Symbol: func_0CE5F8
 * Name: UpdateDriftingSpritePool
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Update callback of a particle type. It adds one frame to the age
 *   of each particle and replaces it with the last one of its batch when the
 *   age reaches the end of its life. The others move: the velocity is
 *   multiplied by the drag of their settings, a constant is added to its
 *   vertical part, and the result is added to the position.
 * Evidence: No direct call exists: LEVEL_01:0x0FF258 registers this function
 *   with a record size of 48 bytes, together with the draw callback at
 *   LEVEL_01:0x0FEAD8, which reads the same record and settings. The names of
 *   the two settings are inferred from the arithmetic.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0CE5F8, LEVEL_21.REL + 0x0CE5F8; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0CE5F8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float rise;
    float drag;
    float size;
    float growth;
} Shape;

typedef struct {
    float age;
    float rate;
    Vec3 position;
    Vec3 velocity;
    float size;
    unsigned int color;
    unsigned int texture;
    Shape *shape;
} Particle;

typedef struct Block {
    struct Block *prev;
    struct Block *next;
    Particle *particles;
    unsigned short start;
    unsigned short count;
} Block;

void func_0CE5F8(Block *head)
{
    Block *block;

    for (block = head->next; block != head; block = block->next) {
        Particle *particle = block->particles + block->start;
        Particle *end = particle + block->count;

        do {
            float age = particle->age + 1.0f;

            if (1.0f - age * particle->rate < 0.0f) {
                *particle = *--end;
            } else {
                Shape *shape = particle->shape;
                Vec3 *position = &particle->position;
                float x, y, z;

                particle->age = age;
                x = shape->drag * particle->velocity.x;
                y = shape->drag * particle->velocity.y + shape->rise;
                z = shape->drag * particle->velocity.z;
                particle->velocity.x = x;
                particle->velocity.y = y;
                particle->velocity.z = z;
                position->x += x;
                position->y += y;
                position->z += z;
                particle++;
            }
        } while (particle != end);
        block->count = end - (block->particles + block->start);
    }
}
