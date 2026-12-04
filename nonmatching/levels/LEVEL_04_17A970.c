/* Metalis and Dayni Moon object update. The GNU EE trial link is 196
 * of 200 bytes in Metalis, with 38 differing words from +0x30.
 * Revisit the first division's load schedule and verify the Dayni Moon
 * helper and data bindings through independent accepted controls.
 */
typedef struct Actor Actor;
typedef struct AnimatedTransform AnimatedTransform;
typedef struct EffectVector EffectVector;
typedef struct ModelTable ModelTable;

typedef struct {
    char pad00[4];
    float rate;
} ActorStateContext;

typedef struct {
    ActorStateContext context;
    char pad08[0xD4 - 0x08];
    AnimatedTransform *transform;
    char padD8[8];
    unsigned char effect[0x18];
    unsigned char drawEffect[0x154 - 0xF8];
    float remaining;
    unsigned int index;
    float velocity;
} ActorState;

struct Actor {
    char pad00[0x34];
    float speed;
    char pad38[0x58 - 0x38];
    ActorState *state;
};

extern float D_002273AC;
extern EffectVector D_002444F0;
extern int D_00244488;
extern ModelTable D_0023A5A8;

extern void func_032A98(Actor *actor, unsigned int index, float fraction, float step);
extern void func_1E7190(unsigned char *effect, int actor, EffectVector *vector);
extern void func_032890(ActorStateContext *context, int actor, AnimatedTransform *transform,
                       float *velocity, int selector);
extern void func_1E1530(ActorState *state, Actor *actor, ModelTable *table, int variant);
extern void func_1F0B48(unsigned char *effect, AnimatedTransform *transform, Actor *actor,
                       float fraction, float speed);
extern void func_1E2520(ActorState *state, Actor *actor);

void func_17A970(Actor *actor)
{
    ActorState *state = actor->state;
    float duration = 20.0f;
    AnimatedTransform *transform;

    func_032A98(actor, state->index, state->remaining / duration, D_002273AC);
    func_1E7190(state->drawEffect, (int)actor, &D_002444F0);
    transform = state->transform;
    func_032890(&state->context, (int)actor, transform, &state->velocity, D_00244488);
    func_1E1530(state, actor, &D_0023A5A8, 1);
    func_1F0B48(state->effect, state->transform, actor,
                state->remaining / duration, actor->speed);
    func_1E2520(state, actor);
}
