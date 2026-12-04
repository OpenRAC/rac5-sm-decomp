/* Multiplayer callback that performs the state-1 setup once.
 * Pending the first pinned link. The LEVEL_18 placement needs its own call and data bindings.
 */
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

void func_171A90(Actor *actor)
{
    ActorState *state = actor->privateState;

    if (actor->state == 1 && state->setupDone == 0) {
        func_170E08(actor, 4, D_001D79A8, D_001D79E8, 0, D_001D79D0,
                    D_001D79F8, &D_002E5A08, D_001D79B8);
        state->setupDone = 1;
        actor->flags |= 0x820U;
        func_06FBD0(actor, 0.0f, 0);
    }
}
