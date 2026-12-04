/* USA LEVEL_01.REL:0x17A5E8, measured with the pinned compiler.
 * 936 of 884 bytes, 226 differing words, first at +0x00.
 * Recover the lifetime of the effect matrix and its parameter records.
 */
typedef struct Obj Obj;
typedef struct EffectTemplate EffectTemplate;

typedef union Matrix {
    float row[4][4];
    float elements[16];
} Matrix;

typedef struct Matrix43 {
    float row[4][3];
} Matrix43;

typedef struct Shape {
    int type;
    float data[9];
} Shape;

typedef struct ShapeList {
    unsigned char count;
    char pad_01[3];
    Shape *items;
} ShapeList;

typedef struct ModelRecord {
    char pad_00[0xC];
    ShapeList *shapes;
    char pad_10[0x24];
} ModelRecord;

typedef struct ModelFeatures {
    char pad_00[0x3C];
    unsigned int flags;
} ModelFeatures;

typedef struct Model {
    char pad_00[4];
    ModelRecord *records;
    char pad_08[8];
    ModelFeatures *features;
} Model;

typedef struct Part {
    char pad_00[0x30];
    signed char status;
} Part;

typedef struct State {
    char pad_00[0x1C];
    float progress;
    float limit;
    Obj *target;
    Matrix43 last_target_matrix;
    Matrix43 relative_matrix;
    float probe[3];
    char pad_94[0x24];
    Part *parts[3];
    unsigned char active[3];
} State;

struct Obj {
    Matrix matrix;
    Model *model;
    unsigned char model_index;
    char pad_45[0x13];
    State *state;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float timer;
};

typedef struct Point {
    float x, y, z;
} Point;

typedef struct Effect {
    Matrix *matrix;
    float angle;
    float fraction;
    const EffectTemplate *data;
} Effect;

typedef struct EffectOptions {
    int code;
    int flags;
} EffectOptions;

extern Obj D_00235140;
extern float D_0020DE4C;
extern float D_00207A34;
extern const EffectTemplate D_00395EE0;

extern void func_128570(Matrix *, Matrix43 *, Matrix *);
extern void func_123BA8(Matrix43 *, Matrix *);
extern void func_17A960(Obj *);
extern unsigned int func_01C3E8(Obj **, int, float *, int, int, int, int, float);
extern int func_01F3B0(float, Point *, Shape *, int, float *);
extern void func_07C670(Obj *, int notify);
extern void func_17AE40(Obj *);
extern void func_06E400(char *);
extern void func_06DEC8(char *);
extern void func_06DF88(Part *);
extern void func_0E2318(EffectOptions *, Effect *, int, float, float);

void func_17A5E8(Obj *obj)
{
    State *state = obj->state;
    Obj *target;
    Obj *hit;
    int recalculate = 0;
    Point player_position;
    ShapeList *shapes;
    Matrix result;
    Effect effect;
    EffectOptions options;
    unsigned int i;

    obj->timer -= 1.0f;
    if (obj->timer < 0.0f) {
        func_07C670(obj, 1);
        return;
    }

    target = state->target;
    if (target != 0) {
        if ((target->flags & 0xF) != 1) {
            func_07C670(obj, 1);
            return;
        }
        if (target->model->features->flags & 8) {
            func_128570(&obj->matrix, &state->relative_matrix, &target->matrix);
            func_123BA8(&state->last_target_matrix, &state->target->matrix);
            recalculate = 1;
        }
    }

    if (state->progress < state->limit) {
        state->progress += 0.5f;
        if (state->limit < state->progress)
            state->progress = state->limit;
        state->probe[0] = obj->matrix.row[3][0] + obj->matrix.row[1][0] * 0.5f;
        state->probe[1] = obj->matrix.row[3][1] + obj->matrix.row[1][1] * 0.5f;
        state->probe[2] = obj->matrix.row[3][2] + obj->matrix.row[1][2] * 0.5f;
        recalculate = 1;
    }
    if (recalculate)
        func_17A960(obj);

    if (func_01C3E8(&hit, 1, state->probe, 0xA9, 0x81, 2, 0, 0.25f)) {
        func_07C670(obj, 1);
        return;
    }

    player_position.x = D_00235140.matrix.row[3][0];
    player_position.y = D_00235140.matrix.row[3][1] + D_0020DE4C;
    player_position.z = D_00235140.matrix.row[3][2];
    shapes = obj->model->records[obj->model_index].shapes;
    if (shapes && func_01F3B0(0.7f, &player_position, shapes->items,
                             shapes->count, obj->matrix.elements)) {
        func_07C670(obj, 1);
        return;
    }

    func_17AE40(obj);
    for (i = 0; i < 3; ++i) {
        if (state->active[i]) {
            Part *part = state->parts[i];

            if (part->status == 3) {
                func_06E400((char *)part);
                func_06DEC8((char *)state->parts[i]);
                state->active[i] = 0;
            } else {
                func_06DF88(part);
            }
        }
    }

    result = obj->matrix;
    result.row[3][0] += obj->matrix.row[1][0] * 0.075f;
    result.row[3][1] += obj->matrix.row[1][1] * 0.075f;
    result.row[3][2] += obj->matrix.row[1][2] * 0.075f;
    effect.matrix = &result;
    effect.angle = 0.0872664675116539f;
    effect.fraction = 0.25f;
    effect.data = &D_00395EE0;
    options.code = (int)D_00207A34;
    options.flags = 0;
    func_0E2318(&options, &effect, 4, 0.0f, 0.0f);
}
