#define ACTIVE_PARTICLE D_0020EA18
#define DESTROY_PARTICLE func_0975C8
#include "particle_release_slot.h" /* sha256: f1d87ab64a45cd74ff9415c362f2dd44c3df03c33955ddb2cba1bc0edc32135a */

void func_1630F0(ParticleOwner *object)
{
    void **slot = object->particle_slots;
    unsigned int i;

    release_particle(slot);
    ++slot;
    for (i = 0; i < 5; ++i) {
        release_particle(slot);
        ++slot;
    }
}
