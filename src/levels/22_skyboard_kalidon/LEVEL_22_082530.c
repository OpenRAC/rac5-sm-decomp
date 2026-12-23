/* RAC5 role
 * Symbol: func_082530
 * Name: UpdateParticleGroups
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Updates all particles of a circular list of groups with
 *   0x6C-byte records. For every active record it stores the address in
 *   D_00155718 and calls its update callback. When the callback has cleared
 *   that word the particle is removed: the first record of the group is
 *   skipped, any other one is overwritten by the last. The group then gets its
 *   new first index and count, and D_00155718 is cleared at the end.
 * Evidence: LEVEL_01:0x093988 hands this address to the particle cache
 *   together with the record size 0x6C, and the accepted LEVEL_01:0x091928
 *   does the same for 0x70-byte records. Particle callbacks release themselves
 *   by clearing D_00155718.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x082530; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x082530 */
typedef struct Particle Particle;

struct Particle {
    void (*update)(Particle *particle);
    int data[26];
};

typedef struct Group {
    int pad00;
    struct Group *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Group;

typedef struct {
    Particle *particle;
} Current;

extern Current D_00155718;

void func_082530(Group *list)
{
    Group *group;

    for (group = list->next; group != list; group = group->next) {
        Particle *first = &group->particles[group->first];
        Particle *end = first + group->count;
        Particle *particle = first;

        do {
            if (particle->update == 0) {
                particle++;
            } else {
                D_00155718.particle = particle;
                particle->update(particle);
                if (D_00155718.particle == 0) {
                    if (particle == first) {
                        first++;
                        particle = first;
                    } else {
                        end--;
                        *particle = *end;
                    }
                } else {
                    particle++;
                }
            }
        } while (particle != end);
        group->count = end - first;
        group->first = first - group->particles;
    }
    D_00155718.particle = 0;
}
