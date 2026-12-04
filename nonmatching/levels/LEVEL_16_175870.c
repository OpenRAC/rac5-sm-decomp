/* USA LEVEL_16.REL 0x175870, 748-byte body.
 * Measured pinned links 724 bytes with 168 differing words.
 * The first differing byte is at +0xC.
 * Confirm the state and picked-target lifetimes around both handle lookups and recursion before retrying the frame difference.
 */
typedef struct Obj Obj;
typedef struct State State;
typedef struct Owner Owner;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    int scaleMode;
    float strength;
    int mode, variant;
} Reaction;

typedef int (*ModelReaction)(Obj *obj, int mode, int variant,
                             Vec3 *position, Vec4 *direction, Obj *source,
                             float strength);

typedef struct {
    char padding00[0x3c];
    unsigned int flags;
} ModelInfo;

typedef struct {
    char padding00[0x10];
    ModelInfo *info;
    char padding14[0xc];
    ModelReaction react;
    char padding24[0x1b];
    unsigned char kind;
} Model;

struct Owner {
    char padding00[0x59c];
    Obj *excluded;
};

struct State {
    Owner *owner;
    char padding04[4];
    unsigned int handles[3];
    char padding14[0x1c];
    unsigned short level, showEffect;
};

struct Obj {
    char padding00[0x20];
    Vec4 direction;
    Vec3 position;
    char padding3c[4];
    Model *model;
    char padding44[0x14];
    State *data;
    char padding5c[8];
    unsigned int flags;
};

typedef struct {
    char padding00[0x48];
    Vec3 position;
} Record;

extern Reaction D_001CDC28[];
extern float D_001E0630;
extern float D_001D8118[], D_001D8144;

extern int func_015538(Obj *obj);
extern int func_0383B8(Owner *owner, Obj *obj);
extern int func_147E20(Obj *obj);
extern Record *func_147E60(unsigned int handle);
extern unsigned int func_147BB0(Vec3 *position, Obj *obj);
extern char *func_1477A0(Obj *obj, int command, Owner *owner,
                         float x, float y, float z);
extern int func_015458(Owner *owner, int event, Obj *obj, int result);
extern unsigned int func_01AA58(Obj **out, int capacity, Vec3 *position,
                                 int type, int flags, int a5, int a6,
                                 float range);

int func_175870(Obj *obj, Obj *target, signed char slot)
{
    State *state;
    Vec3 *position;
    int result, i;

    if (!target || !target->model->react)
        return 0;
    if (func_015538(target) && !func_0383B8(target->data->owner, obj))
        return 0;
    if (!(target->model->info->flags & 2U) && (target->flags & 6U))
        return 0;
    if (func_147E20(target))
        return 0;

    state = obj->data;
    for (i = 0; i < 3; ++i) {
        if (!func_147E60(state->handles[i]))
            break;
    }
    if (i == 3)
        return 0;

    position = &obj->position;
    if (slot >= 0) {
        Record *record = func_147E60(state->handles[slot]);
        if (!record)
            return 0;
        position = &record->position;
    }
    state->handles[i] = func_147BB0(position, target);
    if (state->showEffect && target->model->kind == 1)
        func_1477A0(target, state->level + 0x65, state->owner,
                     90.0f, D_001D8144, 3.0f);

    if (target->model->react) {
        Reaction *reaction = &D_001CDC28[state->level + 0x55];
        float strength = reaction->strength;
        if (reaction->scaleMode > 0 && reaction->scaleMode < 3)
            strength = D_001E0630 * strength;
        result = target->model->react(target, reaction->mode, reaction->variant,
                                      position, &obj->direction, obj, strength);
    } else {
        result = -1;
    }
    func_015458(obj->data->owner, 8, target, result);

    if (slot < 0 && state->level > 1) {
        Record *record = func_147E60(state->handles[i]);
        if (record) {
            Obj *nearby[2];
            unsigned int count, n;
            count = func_01AA58(nearby, 2, &record->position, 0x169, 0x101,
                                2, 1, D_001D8118[state->level]);
            for (n = 0; n < count; ++n) {
                Obj *other = nearby[n];
                if (other != target && other != state->owner->excluded &&
                    other->model->react) {
                    func_175870(obj, other, -1);
                    break;
                }
            }
        }
    }
    return result == 3;
}
