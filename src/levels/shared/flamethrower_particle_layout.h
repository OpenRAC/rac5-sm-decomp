typedef struct FlamethrowerParticles {
    int state_00;
    unsigned int count;
    int state_08;
    char reserved_0c[0x18 - 0x0C];
    void *slots[8];
} FlamethrowerParticles;

typedef struct FlamethrowerOwner {
    char reserved[0x58];
    FlamethrowerParticles *particles;
} FlamethrowerOwner;

extern void *ACTIVE_PARTICLE;
extern void DESTROY_PARTICLE(void *particle);
