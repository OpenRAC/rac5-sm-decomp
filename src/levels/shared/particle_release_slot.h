typedef struct ParticleOwner {
    char reserved[0x58];
    void **particle_slots;
} ParticleOwner;

struct ActiveParticle {
    void *record;
};

extern struct ActiveParticle ACTIVE_PARTICLE;
extern void DESTROY_PARTICLE(void *particle);

static __inline__ void release_particle(void **slot)
{
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
        if (*slot != 0) {
            if (*slot == ACTIVE_PARTICLE.record) {
                ACTIVE_PARTICLE.record = 0;
            } else {
                DESTROY_PARTICLE(*slot);
            }
            *slot = 0;
        }
    } while (0);
}
