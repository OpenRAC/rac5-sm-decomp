/*
 * Apply the current effect state and motion in the actor callback at
 * graphics offset 0xDC.
 * The division-padding profile reproduces all 152 bytes with the
 * measured floating-point argument order.
 */
typedef struct {
    float angle;
    unsigned short timer;
    unsigned short count;
    void *effect;
} EffectState;

typedef struct {
    char pad[0xC];
    float vector[3];
} EffectPreset;

typedef struct {
    char pad[0x24];
    float amount;
    unsigned char mode;
} EffectEmitter;

typedef struct {
    char pad[0x70];
    float angle;
} Transform;

typedef struct {
    float phase;
    float rate;
    char pad08[0x24];
    Transform *transform;
    EffectState effect;
    char pad3c[0x0C];
    EffectEmitter emitter;
    char pad74[0x54];
    float motion;
} State;

typedef struct {
    char pad[0x34];
    float positionY;
    char pad38[0x20];
    State *state;
} Obj;

typedef struct {
    char pad[0x96C];
    float weight;
    float initialWeight;
} Blend;

extern EffectPreset D_00279F88;
extern int D_00279F28;
extern Blend D_002843D0;

extern void func_20ED60(EffectEmitter *, int, EffectPreset *);
extern void func_035B08(State *, int, Transform *, float *, int);
extern void func_21E018(State *, Obj *);
extern void func_21AEB8(float, float, EffectState *, Transform *, Obj *);

void func_16ED30(Obj *object)
{
    State *state = object->state;

    func_20ED60(&state->emitter, (int)object, &D_00279F88);
    func_035B08(state, (int)object, state->transform, &state->motion, D_00279F28);
    func_21E018(state, object);
    func_21AEB8(D_002843D0.weight / D_002843D0.initialWeight, object->positionY,
                &state->effect, state->transform, object);
}
