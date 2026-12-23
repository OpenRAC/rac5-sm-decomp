/* RAC5 role
 * Symbol: func_0F2D18
 * Name: UpdateSurfaceParticlePool
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Update callback of the particles that lie flat on a surface. It
 *   counts down the frames that each particle has left and drops it at zero,
 *   the first one of a batch by moving the start and any other by replacing it
 *   with the last one. A particle that is still in its growing time gets
 *   larger by a fixed step.
 * Evidence: No direct call exists: LEVEL_01:0x0E8118 registers this function
 *   together with the draw callback at LEVEL_01:0x0E7978. LEVEL_01:0x0E81D8
 *   sets the life, the frame at which growing ends and the growth per frame.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0F2D18; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0F2D18 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    Vec3 normal;
    unsigned int color;
    float size;
    float cosine;
    float sine;
    float growRate;
    float fadeRate;
    unsigned int life;
    unsigned int fadeTime;
    unsigned int growEnd;
} Particle;

typedef struct Group {
    struct Group *prev;
    struct Group *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Group;

void func_0F2D18(Group *head)
{
    Group *group;

    for (group = head->next; group != head; group = group->next) {
        Particle *first = group->particles + group->first;
        Particle *end = first + group->count;
        Particle *particle = first;

        do {
            if (--particle->life == 0) {
                if (particle == first) {
                    first++;
                    particle = first;
                } else {
                    *particle = *--end;
                }
            } else {
                if (particle->life >= particle->growEnd) {
                    particle->size += particle->growRate;
                }
                particle++;
            }
        } while (particle != end);
        group->count = end - first;
        group->first = first - group->particles;
    }
}
