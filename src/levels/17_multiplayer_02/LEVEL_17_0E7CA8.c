/* RAC5 role
 * Symbol: func_0E7CA8
 * Name: UpdateBouncingStreaks
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Update callback of falling streaks. It lowers the time of each
 *   particle by its rate, lowers the vertical speed by its gravity and moves
 *   the particle. A particle below its floor value is mirrored above it, its
 *   vertical speed is turned round with a factor of 0.75 and the other two
 *   parts are reduced to 90 percent. Finished particles are removed and the
 *   first index and count of the group are stored.
 * Evidence: No direct call exists: LEVEL_04:0x109210 registers this address
 *   together with the vertex callback LEVEL_04:0x1083B0 and a record size of
 *   52 bytes, and that callback uses the same time, position and velocity
 *   fields.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0E7CA8; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0E7CA8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float time;
    float rate;
    Vec3 position;
    Vec3 velocity;
    unsigned int color;
    float length;
    float gravity;
    float width;
    float floor;
} Particle;

typedef struct Group {
    struct Group *previous;
    struct Group *next;
    Particle *items;
    unsigned short first;
    unsigned short count;
} Group;

static __inline__ void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void func_0E7CA8(Group *list)
{
    Group *group;

    for (group = list->next; group != list; group = group->next) {
        Particle *first = group->items + group->first;
        Particle *end = first + group->count;
        Particle *particle = first;

        do {
            if (particle->time < 0.0f) {
                if (particle == first) {
                    first++;
                    particle++;
                } else {
                    end--;
                    *particle = *end;
                }
            } else {
                float vx;
                float vy;
                float vz;
                float x;
                float y;
                float z;

                particle->time -= particle->rate;
                vx = particle->velocity.x;
                vy = particle->velocity.y - particle->gravity;
                vz = particle->velocity.z;
                x = particle->position.x + vx;
                y = particle->position.y + vy;
                z = particle->position.z + vz;
                if (y < particle->floor) {
                    y = particle->floor * 2.0f - y;
                    vx *= 0.8999999761581421f;
                    vy *= -0.75f;
                    vz *= 0.8999999761581421f;
                }
                Set(&particle->velocity, vx, vy, vz);
                Set(&particle->position, x, y, z);
                particle++;
            }
        } while (particle != end);
        group->count = end - first;
        group->first = first - group->items;
    }
}
