/* USA LEVEL_01.REL at 0x091760. 460 of 456 bytes linked. The first differing
 * word is +0x34 across all 20 placements. Recover the entry preload and the
 * live ranges around the callback and first-record removal.
 */
typedef struct Particle Particle;
typedef struct ParticleGroup ParticleGroup;

struct Particle {
    void (*update)(Particle *particle);
    unsigned char state[0x68];
};

struct ParticleGroup {
    unsigned int reserved_00;
    ParticleGroup *next;
    Particle *storage;
    unsigned short first;
    unsigned short count;
};

extern Particle *D_001F6398;

void func_091760(ParticleGroup *head)
{
    ParticleGroup *group;

    for (group = head->next; group != head; group = group->next) {
        Particle *first = group->storage + group->first;
        Particle *end = first + group->count;
        Particle *particle = first;

        do {
            if (particle->update == 0) {
                ++particle;
            } else {
                D_001F6398 = particle;
                particle->update(particle);

                if (D_001F6398 != 0) {
                    ++particle;
                } else if (particle == first) {
                    ++first;
                    particle = first;
                } else {
                    --end;
                    *particle = *end;
                }
            }
        } while (particle != end);

        group->count = end - first;
        group->first = first - group->storage;
    }

    D_001F6398 = 0;
}
