#define ACTIVE_PARTICLE D_0020B358
#define DESTROY_PARTICLE func_09DF10
#include "particle_release_slot.h" /* sha256: f1d87ab64a45cd74ff9415c362f2dd44c3df03c33955ddb2cba1bc0edc32135a */

extern void func_17B2D8(char *object);

void func_17A808(ParticleOwner *object)
{
    void **slot = object->particle_slots;

    func_17B2D8((char *)object);
    release_particle(slot);
}
