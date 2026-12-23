/* RAC5 role
 * Symbol: func_0E24B8
 * Name: UpdateFireSmoke
 * Kind: descriptive
 * Subsystem: Effects / Fire and smoke
 * Confidence: high
 * Behavior: Update callback of a particle group. It adds one to the age of
 *   every particle. A particle whose age times its rate has passed 1 is
 *   removed: the first one by moving the start of the batch, any other one by
 *   copying the last particle over it. The others get the drag and the lift of
 *   their motion record and move by the new velocity. The first index and the
 *   count of the batch are stored again.
 * Evidence: The accepted LEVEL_01:0x0F9AB8 registers this address with the
 *   draw callback at 0x0F8ED0 for records of 56 bytes; no direct call exists.
 *   The draw callback matches GCS_FIRESMOKE_UpdateAndTesselate of
 *   OpenRAC/rac-sac-decomp, whose motion record begins with lift and drag.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0E24B8; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0E24B8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float lift;
    float drag;
} Config;

typedef struct {
    float age;
    float rate;
    Vec3 position;
    Vec3 velocity;
    char pad_20[0x14];
    Config *config;
} Particle;

typedef struct Batch {
    struct Batch *previous;
    struct Batch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Batch;

static inline void Add(Vec3 *v, float x, float y, float z)
{
    v->x += x;
    v->y += y;
    v->z += z;
}

static inline void Move(Particle *particle)
{
    Config *config = particle->config;
    float velocity_x = config->drag * particle->velocity.x;
    float velocity_y = config->drag * particle->velocity.y + config->lift;
    float velocity_z = config->drag * particle->velocity.z;

    particle->velocity.x = velocity_x;
    particle->velocity.y = velocity_y;
    particle->velocity.z = velocity_z;
    Add(&particle->position, velocity_x, velocity_y, velocity_z);
}

void func_0E24B8(Batch *head)
{
    Batch *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        Particle *first = batch->particles + batch->first;
        Particle *end = first + batch->count;
        Particle *particle = first;

        do {
            float age = particle->age + 1.0f;

            if (1.0f - age * particle->rate < 0.0f) {
                if (particle == first) {
                    first++;
                    particle++;
                } else {
                    *particle = *--end;
                }
            } else {
                particle->age = age;
                Move(particle);
                particle++;
            }
        } while (particle != end);
        batch->count = end - first;
        batch->first = first - batch->particles;
    }
}
