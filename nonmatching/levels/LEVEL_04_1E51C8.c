/* USA LEVEL_04:1E51C8 and LEVEL_08:20CD98.
 * The contact hook accumulates the axial impulse and normalizes the
 * remaining planar direction when its squared length reaches the threshold.

 * Pinned link pending. Check the named square-root fallback and division padding.
 */
typedef struct {
    char pad_00[0x24];
    unsigned int class_id;
} Model;

typedef struct {
    float impulse;
    char pad_04[8];
    float planar_length;
    float planar[2];
    char pad_18[0x40];
    char *effect;
    char pad_5C[0x2C];
    unsigned short effect_timer;
} State;

typedef struct {
    char pad_00[0x20];
    float axis[4];
    char pad_30[0x10];
    Model *model;
    char pad_44[0x14];
    State *state;
} Obj;

extern void func_083F98(char *record);
extern float sqrtf(float value);

void func_1E51C8(Obj *obj, Obj *other, const float *impulse,
                 const float *contact, int flags)
{
    State *state;
    float axial;
    float length_squared;
    float length;
    float inverse;
    float planar[2];

    state = obj->state;
    if (other != 0 && other->model->class_id == 0x85CFFFDCU) {
        if (state->effect != 0) {
            func_083F98(state->effect);
        }
        state->effect_timer = 0;
    }

    axial = obj->axis[0] * impulse[0] + obj->axis[2] * impulse[1];
    state->impulse += axial;
    planar[0] = impulse[0] + obj->axis[0] * -axial;
    planar[1] = impulse[1] + obj->axis[2] * -axial;
    length = state->planar_length;
    state->planar[0] = planar[0] + state->planar[0] * length;
    state->planar[1] = planar[1] + state->planar[1] * length;

    length_squared = state->planar[0] * state->planar[0]
                   + state->planar[1] * state->planar[1];
    length = 0.0f;
    if (!(length_squared < 2.384185791015625e-7f)) {
        length = __builtin_sqrtf(length_squared);
        inverse = 1.0f / length;
        state->planar[0] = inverse * state->planar[0];
        state->planar[1] = inverse * state->planar[1];
    }
    state->planar_length = length;
}
