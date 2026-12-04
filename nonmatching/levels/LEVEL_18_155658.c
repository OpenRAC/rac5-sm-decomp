/* USA REL comparison using pinned / gnu-ee-trial.
 * LEVEL_18.REL:155658 580/568 B, 144 different words, first +0x0.
 * Retry when the following can be checked against retail.
 * Compare the lifetime of the resolved model component and sweep flags against the neighboring initializer.
 */

typedef struct Object Object;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x98];
    float value98;
    char pad9C[4];
    float valueA0;
    char padA4[0x434];
    float value478;
    char pad47C[4];
    float value480;
} ModelData;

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
    unsigned short index;
    unsigned char mode, far;
    Object *object;
} SweepState;

typedef struct { char record[0x68]; } SweepEntry;

typedef struct {
    SweepState sweep;
    float valueA0, value98;
    int variant, pending;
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
extern unsigned char D_001BF0C4;
extern SweepEntry D_001DE778[];
extern int func_073F50(void *, void *, void *);
extern void func_0857A0(SweepEntry *, SweepState *, Vec4 *, Vec4 *, unsigned int);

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

int func_155658(Object *object)
{
    State *state = object->state;
    unsigned int key;
    char *records;
    ClassTable *classes;
    ClassEntry *entry;
    unsigned int word, flags;
    Vec4 lo, hi;
    float dx, dz;
    int far;

    if (!resolveObject((int *)object->init))
        return 0;

    state->sweep.mode = 2;
    state->sweep.index = 0xFFFF;
    state->sweep.object = object;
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
    if (func_073F50(&lo, &hi, object)) {
        dx = hi.x - lo.x;
        dz = hi.z - lo.z;
        if (dx > 8.0f || dz > 8.0f)
            far = 1;
        else
            far = 0;
        state->sweep.far = far;
        func_0857A0(&D_001DE778[far], &state->sweep, &lo, &hi, flags);
    }

    state->pending = 0;
    key = object->classes->entries[object->classIndex].key;
    if (key == 0x3B82E9BAu || key == 0x97990472u)
        state->variant = 1;
    records = object->classes->entries[object->classIndex].model->records + state->variant * 0xF8;
    state->valueA0 = ((ModelData *)records)->valueA0;
    records = object->classes->entries[object->classIndex].model->records + state->variant * 0xF8;
    state->value98 = ((ModelData *)records)->value98;
    object->flags |= 0x20;
    object->byte76 = D_001BF0C4;
    return 1;
}
