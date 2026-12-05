struct ActiveParticle {
    void *record;
};

extern struct ActiveParticle ACTIVE_PARTICLE;
extern void DESTROY_PARTICLE(void *particle);

struct MicroBotParticleSlots {
    void *first;
    void *second;
    char reserved_08[0x18];
    int state_20;
};

struct MicroBotParticleOwner {
    char reserved[0x58];
    struct MicroBotParticleSlots *particles;
};

static __inline__ void release_microbot_particle(void *particle)
{
    if (particle == 0)
        return;
    if (particle == ACTIVE_PARTICLE.record)
        ACTIVE_PARTICLE.record = 0;
    else
        DESTROY_PARTICLE(particle);
}
