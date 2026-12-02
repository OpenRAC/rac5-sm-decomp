/* USA LEVEL_09.REL at 0x19EA00. pinned linked 752/788 bytes.
 * 190 differing words. First difference +0x00.
 * Recover the original scheduling around the named clear and the independent owner of the mode settings table.
 */

typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;
typedef struct { char data[0x68]; } Region;
typedef struct {
    char pad00[0xC];
    void *shapes[3];
    char pad18[0x10];
    float range;
    char pad2C[8];
} ModelEntry;
typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char group;
} Model;

static __inline__ unsigned int ProxyFlags(const Model *model, unsigned int index,
                                          unsigned int flags)
{
    const ModelEntry *entry = &model->entries[index];
    unsigned int mask = (flags & 0x1420) | 1;

    if (entry->shapes[0] != 0)
        mask |= 0x80;
    if (entry->shapes[1] != 0)
        mask |= 0x100;
    if (entry->shapes[2] != 0)
        mask |= 0x200;
    if (model->group == 1)
        mask |= 0x800;
    if (flags & 8)
        mask |= 0x400;
    return mask;
}

typedef struct Object Object;
typedef void (*Update)(Object *object);
typedef struct {
    char pad00[0xDC];
    Update update;
} Callbacks;

typedef union {
    unsigned int offset;
    void *pointer;
} Ref;

typedef struct {
    unsigned char pad00[0x29];
    unsigned char control;
    char pad2A[6];
    Object *parent;
    Object *trigger;
    char pad38[4];
    Ref refs[2];
    char pad44[2];
    unsigned char requested;
    unsigned char skip_region;
    unsigned char use_refs;
} Params;

typedef struct {
    unsigned short index;
    unsigned char kind;
    unsigned char region;
    Object *target;
    Vec3 low, high;
    unsigned char target_region;
    char pad21;
    unsigned short flags;
    char pad24[8];
    float setting;
    char pad30[0x6C];
    Vec3 ratios;
    char padA8;
    unsigned char fieldA9;
    unsigned char fieldAA;
    char padAB[2];
    unsigned char fieldAD;
    unsigned char fieldAE;
    char padAF[5];
} State;

struct Object {
    char pad00[0x30];
    Vec3 position;
    char pad3C[4];
    Model *model;
    unsigned char index;
    unsigned char mode;
    char pad46[2];
    Callbacks *callbacks;
    char pad4C[8];
    Params *params;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0xF];
    unsigned char field77;
    unsigned int state_flags;
};

typedef struct {
    struct { float field00, value; float field08, field0C; } mode[4];
} Settings;

extern Region D_00216E78[];
extern char *D_001F0894;
extern Settings D_00203A00[];
extern int D_002043F0;
extern void *memset(void *p, int value, unsigned int count);
extern int func_02E790(unsigned char *params, void *object);
extern void func_0133E8(State *state, Object *object, int mode, int flags);
extern void func_163230(Object *parent, Object *member, Update callback);
extern void func_1A0140(Object *object);
extern void func_1A0700(Object *object);
extern void func_1A0468(Object *object);
extern void func_0919C8(Region *region, State *state, Vec4 *lo, Vec4 *hi,
                       unsigned int flags);
extern int func_027298(void);
extern void func_1B6948(void *object, void *ratios);

static __inline__ int Rebase(Ref *ref)
{
    unsigned int offset = ref->offset;
    if (offset == 0)
        return 0;
    ref->pointer = D_001F0894 + offset;
    return 1;
}

int func_19EA00(Object *object)
{
    State *state = object->state;
    Params *params = object->params;
    int mode;

    object->state_flags = (object->state_flags & 0xFFF0FFFFu) | 0x20000;
    memset(state, 0, sizeof(*state));
    if (object->mode >= 4 ||
        !func_02E790((unsigned char *)params, object) || params->trigger == 0)
        return 0;

    func_0133E8(state, object, 1, 0x1010);
    if (params->parent != 0) {
        if (object->mode == 2)
            func_163230(params->parent, object, func_1A0700);
        else
            func_163230(params->parent, object, func_1A0140);
    }

    if (params->skip_region == 0) {
        Object *target = state->target;
        Vec4 lo, hi;
        unsigned int mask;
        unsigned int region;

        lo.x = state->low.x + target->position.x;
        lo.y = state->low.y + target->position.y;
        lo.z = state->low.z + target->position.z;
        hi.x = state->high.x + target->position.x;
        hi.y = state->high.y + target->position.y;
        hi.z = state->high.z + target->position.z;
        mask = ProxyFlags(target->model, target->index, target->flags);
        region = state->target_region;
        state->region = region;
        func_0919C8(&D_00216E78[region], state, &lo, &hi, mask | state->flags);
    }

    if (params->use_refs && (!Rebase(&params->refs[0]) || !Rebase(&params->refs[1])))
        return 0;
    object->field77 = 40;
    mode = func_027298();
    state->setting = D_00203A00[D_002043F0 - 1].mode[mode].value;
    object->model->entries[object->index].range = 0.6f;
    state->fieldAD = 0;
    state->fieldA9 = 0;
    object->callbacks->update = func_1A0468;
    if (params->requested != 0)
        params->control = 3;
    state->fieldAE = 0;
    state->fieldAA = 0xFF;
    func_1B6948(object, &state->ratios);
    return 1;
}
