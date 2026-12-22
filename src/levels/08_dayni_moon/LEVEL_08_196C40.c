/* RAC5 role
 * Symbol: func_196C40
 * Name: SetGrindrailGateSwitch
 * Kind: descriptive
 * Subsystem: Moby / GrindrailGate
 * Confidence: high
 * Behavior: Sets or clears one bit of the gate's switch word. When the word
 *   equals the wanted pattern and the gate is still closed, it marks the gate
 *   open, sets a negative rate, removes it from its collision grid and plays
 *   the gate sound if one is loaded. When the pattern is lost again it marks
 *   the gate closed, sets a positive rate, builds a collision mask from the
 *   current model part and registers the gate in grid 0, or grid 1 when its
 *   bounds exceed 8 units.
 * Evidence: The sound global D_003E6CF0 is filled by the GrindrailGate level
 *   setup callback, func_09D778 releases the grid entry and func_09D190
 *   receives the grid, both bounds and the mask. Which position the sign of
 *   the rate stands for is inferred from the open byte.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x196C40; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x196C40 */
typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct ModelPart {
    char pad_00[0xC];
    int shape_0C;
    int shape_10;
    int shape_14;
    char pad_18[0x34 - 0x18];
} ModelPart;

typedef struct Model {
    char pad_00[4];
    ModelPart *parts_04;
    char pad_08[0x3F - 0x08];
    unsigned char kind_3F;
} Model;

typedef struct Grid {
    char pad_00[0x68];
} Grid;

typedef struct State {
    unsigned short handle_00;
    char pad_02;
    unsigned char grid_03;
    void *shape_04;
    char pad_08[4];
    unsigned int wanted_0C;
    unsigned int switches_10;
    char pad_14[4];
    float rate_18;
} State;

typedef struct Sound {
    char pad_00[0x14];
    float value_14;
    float value_18;
    float value_1C;
    float value_20;
} Sound;

typedef struct Object {
    char pad_00[0x40];
    Model *model_40;
    unsigned char part_44;
    unsigned char open_45;
    char pad_46[0x58 - 0x46];
    State *state_58;
    char pad_5C[0x64 - 0x5C];
    unsigned int flags_64;
} Object;

extern Grid D_0027E978[];
extern Sound *D_003E6CF0;
extern void func_09D778(Grid *grid, unsigned int index);
extern void func_088940(Object *object, Sound *sound, void **handle, int loop, int arg4, int arg5, unsigned char priority, int arg7,
                        float value0, float value1, float value2, float value3);
extern int func_089D30(Vec4 *low, Vec4 *high, void *shape);
extern void func_09D190(Grid *grid, State *state, Vec4 *low, Vec4 *high, unsigned int mask);

static __inline__ void Release(Grid *grid, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_09D778(grid, *handle);
        *handle = 0xFFFF;
    }
}

static __inline__ int IsWide(Vec4 *low, Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Register(State *state, Vec4 *low, Vec4 *high, unsigned int mask, int grid)
{
    state->grid_03 = grid;
    func_09D190(&D_0027E978[grid], state, low, high, mask);
}

void func_196C40(Object *object, int index, int on)
{
    State *state = object->state_58;
    Vec4 low;
    Vec4 high;
    unsigned int bit = 1 << index;
    unsigned int mask;
    unsigned int wanted;

    if (on)
        state->switches_10 |= bit;
    else
        state->switches_10 &= ~bit;
    wanted = state->wanted_0C;
    if (state->switches_10 == wanted) {
        if (object->open_45 == 0) {
            object->open_45 = 1;
            state->rate_18 = -0.033333335f;
            Release(&D_0027E978[state->grid_03], &state->handle_00);
            if (D_003E6CF0 != 0)
                func_088940(object, D_003E6CF0, 0, 0, 0, 0, 0, 1,
                            D_003E6CF0->value_14, D_003E6CF0->value_18, D_003E6CF0->value_1C, D_003E6CF0->value_20);
        }
    } else if (object->open_45 == 1) {
        Model *model;
        ModelPart *part;
        unsigned int base;

        object->open_45 = 0;
        state->rate_18 = 0.033333335f;
        model = object->model_40;
        part = &model->parts_04[object->part_44];
        base = object->flags_64 & 0x1420;
        if (part->shape_0C != 0)
            mask = base | 0x81;
        else
            mask = base | 1;
        if (part->shape_10 != 0)
            mask |= 0x100;
        if (part->shape_14 != 0)
            mask |= 0x200;
        if (model->kind_3F == 1)
            mask |= 0x800;
        if ((object->flags_64 >> 3) & 1)
            mask |= 0x400;
        if (func_089D30(&low, &high, state->shape_04))
            Register(state, &low, &high, mask, IsWide(&low, &high));
    }
}
