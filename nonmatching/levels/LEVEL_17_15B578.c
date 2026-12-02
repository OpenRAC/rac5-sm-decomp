/* Initializes the PlayerTurret state and registers its collision bounds.
 * USA LEVEL_17.REL at 0x15B578. pinned/gnu-ee-trial with -O2 -G0.
 * LEVEL_17.REL at 0x15B578, 416/408 bytes, 99 differing words, first at
 * +0x0.
 * The callback descriptor gives a 0x4C-byte state. The memset import is
 * correct and currently lands one word after its retail site. Reopen after
 * recovering the flag-selection lifetimes and first call schedule.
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

typedef struct {
    unsigned short handle;
    unsigned char kind;
    unsigned char pool;
    Obj *object;
} Slot;

typedef struct {
    char pad0[0x18];
    float field18;
    char pad1C[8];
    int field24;
    char pad28[8];
    Slot slot;
    float timer;
    char pad3C[0xC];
    unsigned char mode;
    char pad49[3];
} State;

struct Obj {
    char pad0[0x40];
    Model *model;
    unsigned char modelIndex;
    char pad45[0x13];
    State *state;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    char data[0x68];
} Pool;

extern void *memset(void *dst, int value, unsigned int size);
extern Model *D_001B1564;
extern Pool D_001CF6F8[];
extern int func_107580(unsigned int type, int count);
extern int func_074FD0(void *first, void *second, void *object);
extern void func_086898(Pool *pool, Slot *slot, Vec4 *lo, Vec4 *hi, unsigned int flags);

int func_15B578(Obj *object)
{
    State *state = object->state;
    Model *model;
    ModelEntry *entry;
    Vec4 lo, hi;
    unsigned int flags;
    int pool;

    memset(state, 0, sizeof(*state));
    state->field18 = 1.0f;
    state->timer = 200.0f;
    state->field24 = func_107580(0x39, 8);
    state->mode = 0;
    if (D_001B1564 == 0)
        D_001B1564 = object->model;

    state->slot.kind = 2;
    state->slot.object = object;
    state->slot.handle = 0xFFFF;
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

    if (func_074FD0(&lo, &hi, state->slot.object)) {
        pool = hi.x - lo.x > 8.0f || hi.z - lo.z > 8.0f;
        state->slot.pool = pool;
        func_086898(&D_001CF6F8[pool], &state->slot, &lo, &hi, flags | 0x10);
    }
    object->flags |= 0x400;
    return 1;
}
