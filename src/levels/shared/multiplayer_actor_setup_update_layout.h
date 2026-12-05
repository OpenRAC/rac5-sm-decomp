typedef struct EffectGroup EffectGroup;

typedef struct {
    char pad00[0x37];
    unsigned char setupDone;
} ActorState;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x58 - 0x46];
    ActorState *privateState;
    char pad5C[0x64 - 0x5C];
    unsigned int flags;
} Actor;

extern const unsigned int D_001D79A8[];
extern const int D_001D79E8[];
extern const float D_001D79D0[];
extern const int D_001D79F8[];
extern const float D_001D79B8[];
extern EffectGroup D_002E5A08;

extern void func_170E08(Actor *actor, unsigned int count,
                        const unsigned int *ids, const int *jointIndices,
                        int variant, const float *effectRange, const int *settings,
                        EffectGroup *group, const float *effectParameters);
extern void func_06FBD0(Actor *actor, float blend, unsigned int index);
