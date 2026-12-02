/* Update the object's animation matrix and its attached effects. */
typedef struct Actor Actor;
typedef struct AnimatedMatrix AnimatedMatrix;

typedef struct {
    float weight;
    unsigned short flags;
    unsigned short timer;
    void *handle;
} EffectBlend;

typedef struct {
    unsigned char pad00[0x24];
    float amount;
    unsigned char mode;
} ModeEffect;

typedef struct {
    unsigned char pad00[0x0C];
    float position[3];
} EffectPreset;

typedef struct {
    unsigned char pad00[0x1C];
    float emission_counter;
    unsigned char pad20[0x20];
    AnimatedMatrix *matrix;
    EffectBlend blend;
    unsigned char pad50[0x0C];
    ModeEffect mode_effect;
    unsigned char pad88[0x54];
    float rotation_velocity;
} ActorState;

struct Actor {
    unsigned char pad00[0x34];
    float height;
    unsigned char pad38[0x20];
    ActorState *state;
};

typedef struct {
    unsigned char pad00[0x96C];
    float blend_weight;
    float reference_weight;
} BlendGlobals;

extern int D_00244A38;
extern BlendGlobals D_0024F950;
extern EffectPreset D_00244AA0;
extern void func_032890(ActorState *state, Actor *actor, AnimatedMatrix *matrix,
                        float *velocity, int joint);
extern void func_1E5E58(ActorState *state, Actor *actor);
extern void func_1F0B48(EffectBlend *blend, AnimatedMatrix *matrix, Actor *actor,
                        float ratio, float height);
extern void func_1E7190(ModeEffect *effect, Actor *actor, EffectPreset *preset);

void func_1675E8(Actor *actor)
{
    ActorState *state = actor->state;

    func_032890(state, actor, state->matrix, &state->rotation_velocity, D_00244A38);
    func_1E5E58(state, actor);
    func_1F0B48(&state->blend, state->matrix, actor,
                D_0024F950.blend_weight / D_0024F950.reference_weight, actor->height);
    func_1E7190(&state->mode_effect, actor, &D_00244AA0);
}
