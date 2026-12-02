/* Initializes the MP04 Cowverter, including the relative configuration
 * reference and collision registration.
 * USA LEVEL_19.REL at 0x15BDE0. pinned/gnu-ee-trial with -O2 -G0.
 * LEVEL_19.REL at 0x15BDE0, 412/416 bytes, 103 differing words, first at
 * +0x0.
 * The reference is rebased even when its original offset is zero. Reopen
 * after verifying the lifetime of the offset test through the store and the
 * shape of the bounds registration call.
 */
typedef struct Obj Obj;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad0[0xC];
    int fieldC;
    int field10;
    int field14;
    char pad18[0x1C];
} ModelEntry;

typedef struct {
    char pad0[4];
    ModelEntry *entries;
    char pad8[0x37];
    unsigned char mode;
} Model;

typedef union {
    unsigned int offset;
    char *config;
} ConfigRef;

typedef struct {
    char pad0[4];
    ConfigRef ref;
} Owner;

typedef struct {
    unsigned short handle;
    unsigned char kind;
    unsigned char pool;
    Obj *object;
    int property;
    unsigned char phase;
} State;

struct Obj {
    char pad0[0x40];
    Model *model;
    unsigned char modelIndex;
    char pad45[0xF];
    Owner *owner;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0xF];
    unsigned char color;
};

typedef struct {
    char data[0x68];
} Pool;

extern char *D_001B5A24;
extern Pool D_001DE578[];
extern unsigned int func_1135A8(void);
extern void func_076500(Obj *object);
extern int func_0749E8(void *first, void *second, void *object);
extern void func_086308(Pool *pool, State *state, Vec4 *lo, Vec4 *hi, unsigned int flags);

int func_15BDE0(Obj *object)
{
    Owner *owner = object->owner;
    unsigned int offset = owner->ref.offset;
    unsigned int mode;
    State *state;
    Model *model;
    ModelEntry *entry;
    Vec4 lo, hi;
    unsigned int flags;
    int pool;

    owner->ref.config = D_001B5A24 + offset;
    if (offset == 0)
        return 0;

    mode = func_1135A8();
    if (mode - 1 < 2) {
        func_076500((Obj *)owner->ref.config);
        return -1;
    }

    state = object->state;
    state->kind = 2;
    state->handle = 0xFFFF;
    state->object = object;
    model = object->model;
    entry = &model->entries[object->modelIndex];
    flags = (object->flags & 0x1420) | 1;
    if (entry->fieldC)
        flags |= 0x80;
    if (entry->field10)
        flags |= 0x100;
    if (entry->field14)
        flags |= 0x200;
    if (model->mode == 1)
        flags |= 0x800;
    if (object->flags & 8)
        flags |= 0x400;

    if (func_0749E8(&lo, &hi, object)) {
        pool = hi.x - lo.x > 8.0f || hi.z - lo.z > 8.0f;
        state->pool = pool;
        func_086308(&D_001DE578[pool], state, &lo, &hi, flags | 0x10);
    }
    state->property = 0;
    state->phase = 3;
    object->color = 0x60;
    return 1;
}
