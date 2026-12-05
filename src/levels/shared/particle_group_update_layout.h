typedef struct ParticleParameters ParticleParameters;

typedef struct ParticleGroup {
    unsigned char pad_00[4];
    struct ParticleGroup *next;
    unsigned char pad_08[0x0C];
    ParticleParameters *parameters;
} ParticleGroup;

extern void func_075AC0(ParticleGroup *node, ParticleParameters *parameters);
