/* USA LEVEL_04 object update callback. */
typedef struct Mat Mat;
typedef struct Obj Obj;
typedef struct EffectParams EffectParams;

typedef struct {
    char pad_00[8];
    void *handle;
} Effect;

typedef struct {
    char pad_00[0x24];
    float amount;
    unsigned char mode;
} RenderState;

typedef struct {
    char pad_00[4];
    float rate;
    char pad_08[0x14];
    float accumulator;
    char pad_20[0x20];
    Effect effect;
    char pad_4C[0xC];
    RenderState render;
    char pad_84[0x30];
    Mat *matrix;
    char pad_B8[4];
    float time;
    unsigned int index;
    float angular_velocity;
} State;

struct Obj {
    char pad_00[0x34];
    float size;
    char pad_38[0x20];
    State *state;
};

extern EffectParams D_00244AA0;
extern int D_00244A38;
extern const float D_002273AC;

extern void func_1E7190(RenderState *state, Obj *object, EffectParams *params);
extern void func_032890(State *state, Obj *object, Mat *matrix, float *velocity, int selector);
extern void func_1F0B48(Effect *effect, Mat *matrix, Obj *object, float time, float size);
extern void func_1E5E58(State *state, Obj *object);
extern void func_032A98(Obj *object, unsigned int index, float time, float strength);

void func_17CA90(Obj *object)
{
    State *state = object->state;
    float duration = 20.0f;

    func_1E7190(&state->render, object, &D_00244AA0);
    func_032890(state, object, state->matrix, &state->angular_velocity, D_00244A38);
    func_1F0B48(&state->effect, state->matrix, object, state->time / duration, object->size);
    func_1E5E58(state, object);
    func_032A98(object, state->index, state->time / duration, D_002273AC);
}
