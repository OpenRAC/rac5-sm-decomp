/* USA REL comparison using pinned / gnu-ee-trial.
 * LEVEL_18.REL:155CC8 548/540 B, 134 different words, first +0x4.
 * Retry when the following can be checked against retail.
 * Recover callback registration typedefs from the recipient and compare the lifetime of the signed mode and unsigned holder type.
 */

typedef struct Object Object;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x0C];
    char *records;
} Model;

typedef struct {
    char pad00[4];
    Model *model;
    char pad08[4];
    int flags0C, flags10, flags14;
    char pad18[8];
    unsigned int key;
    char pad24[0x10];
} ClassEntry;

typedef struct {
    char pad00[4];
    ClassEntry *entries;
    char pad08[0x37];
    unsigned char flags3F;
} ClassTable;

typedef struct {
    int handle;
    char pad04[0x0A];
    unsigned char mode, far;
    Object *object;
    int pending;
} SweepHandle;

typedef struct { char record[0x68]; } SweepEntry;

typedef struct {
    int reference;
    unsigned char type;
} Holder;

typedef struct {
    int status;
    SweepHandle sweep;
    char pad1C[4];
    float range;
    unsigned int key;
    float scale;
    unsigned char armed;
} State;

struct Object {
    char pad00[0x40];
    ClassTable *classes;
    unsigned char classIndex, mode;
    char pad46[2];
    char pad48[0x0C];
    char *init;
    State *state;
    char pad5C[8];
    unsigned int flags;
    int id68;
    unsigned int id6C;
    float timer;
    char pad74[2];
    unsigned char byte76, byte77;
};

extern char *D_001B5D24;
extern SweepEntry D_001DE778[];
extern unsigned int func_111BB8(void);
extern unsigned int func_111BF0(void);
extern unsigned int func_1140D8(unsigned int);
extern int func_073F50(void *, void *, void *);
extern void func_085AA0(SweepEntry *, SweepHandle *, Vec4 *, Vec4 *, unsigned int);
extern void func_16E080(void *, void *, void *, void *);
extern char D_001563C0[], D_00156610[];

static __inline__ int resolveObject(int *slot)
{
    int offset = *slot;
    char *pointer;
    if (offset == 0)
        return 0;
    pointer = D_001B5D24 + offset;
    if (((Object *)pointer)->classes == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (int)pointer;
    return 1;
}

int func_155CC8(Object *object)
{
    Holder *holder;
    State *state;
    SweepHandle *handle;
    ClassTable *classes;
    ClassEntry *entry;
    unsigned int word, flags;
    Vec4 lo, hi;
    float dx, dz;
    int far;

    if (func_111BB8())
        return -1;
    holder = (Holder *)object->init;
    if (func_111BF0() && holder->type == 1)
        return -1;
    state = object->state;
    if (!resolveObject(&holder->reference))
        return 0;

    object->id6C = func_1140D8(holder->type);
    handle = &state->sweep;
    handle->object = object;
    handle->mode = 2;
    handle->pending = 0;
    handle->handle = 0;
    classes = object->classes;
    entry = &classes->entries[object->classIndex];
    word = object->flags;
    flags = (word & 0x1420) | 1;
    if (entry->flags0C)
        flags = (word & 0x1420) | 0x81;
    if (entry->flags10)
        flags |= 0x100;
    if (entry->flags14)
        flags |= 0x200;
    if (classes->flags3F == 1)
        flags |= 0x800;
    if ((word >> 3) & 1)
        flags |= 0x400;
    if (func_073F50(&lo, &hi, handle->object)) {
        dx = hi.x - lo.x;
        dz = hi.z - lo.z;
        if (dx > 8.0f || dz > 8.0f)
            far = 1;
        else
            far = 0;
        handle->far = far;
        func_085AA0(&D_001DE778[far], handle, &lo, &hi, flags);
    }

    func_16E080(D_001563C0, D_00156610, object->classes, 0);
    state->armed = 1;
    state->key = 0x89719487u;
    state->scale = 1.0f;
    state->range = 9.0f;
    state->status = 0;
    object->byte77 = 0x60;
    object->id68 = -1;
    return 1;
}
