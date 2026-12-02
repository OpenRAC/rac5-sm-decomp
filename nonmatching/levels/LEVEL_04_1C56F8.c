/* USA LEVEL_04.REL 0x1C56F8, 396 bytes.
 * Measured with pinned/gnu-ee-trial (-O2 -G0).
 * 356/396 bytes, 97 differing words, first word +0x8.
 * Recover the hit-result structure and the lifetimes of the three stack arguments through func_0201F0.
 */
typedef struct Obj Obj;

typedef struct {
    char pad00[0x20];
    unsigned int type;
    char pad24[0x10];
} Entry;

typedef struct {
    char pad00[4];
    Entry *entries;
} Model;

typedef struct {
    char pad00[0xC];
    unsigned short flags;
    char pad0E[0xA];
    Obj *linked;
} State;

struct Obj {
    char pad00[0x20];
    float axis[3];
    char pad2C[4];
    float position[3];
    char pad3C[4];
    Model *model;
    unsigned char index;
    char pad45[0x13];
    State *state;
};

typedef struct {
    float fields[4];
    Obj *obj;
    int kind;
} Hit;

extern float D_249F04;
extern int func_0201F0(float rise, float *out, Hit *hit, float *position, int flags, int other);

Obj *func_1C56F8(Obj *obj, float *out)
{
    State *state = obj->state;
    Hit hit;
    float probe[3];
    float height = 0.0f;
    unsigned char found;
    Obj *result;

    hit.kind = 0;
    hit.obj = 0;
    probe[0] = obj->axis[0] * -0.125f;
    probe[1] = obj->axis[1] * -0.125f;
    probe[2] = obj->axis[2] * -0.125f;
    probe[0] += obj->position[0];
    probe[1] += 0.2f;
    probe[1] += obj->position[1];
    probe[2] += obj->position[2];
    if (state->linked)
        state->linked->state->flags |= 8;
    state->flags |= 8;
    found = func_0201F0(probe[1] - D_249F04, &height, &hit, probe, 8, 0);
    state->flags &= ~8;
    if (state->linked) {
        state->linked->state->flags &= ~8;
        state->linked = 0;
    }
    if (!found || hit.kind != 2) {
        *out = 0.0f;
        return 0;
    }

    result = hit.obj;
    if (result->model->entries[result->index].type == 0xF72A11E0U)
        result = 0;
    *out = height;
    return result;
}
