/* RAC5 role
 * Symbol: func_0FA478
 * Name: UpdateDoubleSpritePool
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Update callback of a particle type. It takes one step from the
 *   time that is left of each particle and drops it below zero, the first one
 *   of a batch by moving the start and any other by replacing it with the last
 *   one. The others move with a velocity that is multiplied by the drag of
 *   their settings and gets a constant vertical addition.
 * Evidence: No direct call exists: LEVEL_01:0x0FB1E0 registers this function
 *   with a record size of 56 bytes, together with the draw callback at
 *   LEVEL_01:0x0FA608, which uses the same record. The names of the two
 *   settings are inferred from the arithmetic.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0FA478; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0FA478 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float rise;
    float drag;
    float inner_end;
    float inner_start;
    float outer_end;
    float outer_start;
    float fade;
} Settings;

typedef struct {
    float time;
    float step;
    Vec3 position;
    Vec3 velocity;
    float size;
    unsigned int color;
    float light;
    float light_rate;
    unsigned int corners;
    const Settings *settings;
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Batch;

void func_0FA478(Batch *head)
{
    Batch *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        Particle *first = batch->particles + batch->first;
        Particle *end = first + batch->count;
        Particle *particle = first;

        do {
            float time = particle->time - particle->step;

            if (time < 0.0f) {
                if (particle == first) {
                    first++;
                    particle++;
                } else {
                    *particle = *--end;
                }
            } else {
                const Settings *settings = particle->settings;
                Vec3 *position = &particle->position;
                float x, y, z;

                particle->time = time;
                x = settings->drag * particle->velocity.x;
                y = settings->drag * particle->velocity.y + settings->rise;
                z = settings->drag * particle->velocity.z;
                particle->velocity.x = x;
                particle->velocity.y = y;
                particle->velocity.z = z;
                position->x += x;
                position->y += y;
                position->z += z;
                particle++;
            }
        } while (particle != end);
        batch->count = end - first;
        batch->first = first - batch->particles;
    }
}
