/* USA REL comparison using pinned / gnu-ee-trial.
 * LEVEL_18.REL:157C30 624/636 B, 138 different words, first +0x4.
 * Retry when the following can be checked against retail.
 * Compare the shared sweep block with its neighboring accepted initializer and preserve each model field reload.
 */

typedef struct Object Object;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x478];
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
    int pending, latched;
    SweepState sweep;
    float value10, value14, value18;
    char pad1C[8];
    float axisX, axisY, axisZ;
    int slot;
    float phase, speed, initial;
    unsigned char active, pad41, byte42, byte43;
} State;

struct Object {
    Vec4 axis0, axis1, axis2, position;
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

extern int func_111BB8(void);
extern int func_111BF0(void);
extern int func_11CB08(unsigned int, unsigned int);
extern void func_11CA18(float, float, int);
extern void func_158B60(Object *, int);

int func_157C30(Object *object)
{
    State *state;
    ClassTable *classes;
    ClassEntry *entry;
    unsigned int word, flags;
    Vec4 lo, hi;
    float dx, dz, initial;
    int far, slot;

    if (func_111BB8())
        return -1;
    if (!resolveObject((int *)object->init))
        return 0;

    state = object->state;
    state->initial = 0.0f;
    state->active = 0xFF;
    initial = state->initial;
    state->byte42 = 0;
    state->value18 = initial;
    state->byte43 = 0;
    state->latched = 0;
    state->pending = 0;
    state->value10 = initial;
    state->value14 = initial;
    state->axisX = object->axis2.x;
    state->axisY = object->axis2.y;
    state->axisZ = object->axis2.z;
    state->sweep.object = object;
    state->sweep.mode = 2;
    state->sweep.index = 0xFFFF;
    classes = object->classes;
    entry = &classes->entries[object->classIndex];
    word = object->flags;
    flags = (word & 0x1420) | 0x81;
    if (!entry->flags0C)
        flags = (word & 0x1420) | 1;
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
        func_0857A0(&D_001DE778[far], &state->sweep, &lo, &hi, flags | 0x10);
    }

    slot = func_11CB08(0xFFFFFFFFu, 6);
    state->slot = slot;
    func_11CA18(2002.0f, 2.0f, slot);
    state->speed = ((ModelData *)object->classes->entries[object->classIndex].model->records)->value480;
    state->phase = ((ModelData *)object->classes->entries[object->classIndex].model->records)->value478;
    object->flags |= 0x20;
    if (func_111BF0())
        func_158B60(object, 1);
    return 1;
}
