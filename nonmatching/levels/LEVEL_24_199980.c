/* USA REL comparison using pinned / gnu-ee-trial.
 * LEVEL_24.REL:199980 540/528 B, 132 different words, first +0x0.
 * Retry when the following can be checked against retail.
 * Compare the near/far sweep block to the adjacent accepted initializer, accounting for its different outcomes.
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
    unsigned short index;
    unsigned char mode, far;
    Object *object;
} SweepState;

typedef struct { char record[0x68]; } SweepEntry;

typedef struct {
    SweepState sweep;
    Object *attached;
    int pending;
    unsigned char active;
} State;

typedef struct {
    char pad00[0xDC];
    void (*callback)(void *);
} CallbackSlot;

struct Object {
    Vec4 axis0, axis1, axis2, position;
    ClassTable *classes;
    unsigned char classIndex, mode;
    char pad46[2];
    CallbackSlot *callbackSlot;
    char pad4C[8];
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

extern SweepEntry D_001FB5F8[];
extern int func_07C030(void *, void *, void *);
extern void func_08E070(SweepEntry *, SweepState *, Vec4 *, Vec4 *, unsigned int);
extern int func_19A080(void);
extern void func_199F48(void *);
extern void func_024DB0(int, unsigned char, unsigned char);

static __inline__ void scaleAxis(Vec4 *axis, float factor)
{
    axis->x *= factor;
    axis->y *= factor;
    axis->z *= factor;
}

int func_199980(Object *object)
{
    State *state = object->state;
    Object *attached;
    ClassTable *classes;
    ClassEntry *entry;
    unsigned int word, flags;
    Vec4 lo, hi;
    float dx, dz;
    int far;

    state->sweep.mode = 2;
    state->sweep.index = 0xFFFF;
    state->sweep.object = object;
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
    flags |= 0x4010;
    if (func_07C030(&lo, &hi, object)) {
        dx = hi.x - lo.x;
        dz = hi.z - lo.z;
        if (dx > 8.0f || dz > 8.0f)
            far = 1;
        else
            far = 0;
        state->sweep.far = far;
        func_08E070(&D_001FB5F8[far], &state->sweep, &lo, &hi, flags);
    }

    state->pending = 0;
    state->active = 1;
    scaleAxis(&object->axis2, 1.2f);
    scaleAxis(&object->axis0, 1.2f);
    scaleAxis(&object->axis1, 1.2f);
    attached = (Object *)func_19A080();
    state->attached = attached;
    if (attached)
        attached->flags |= 0x20;
    object->flags |= 0x40000;
    object->callbackSlot->callback = func_199F48;
    func_024DB0(0x99, 5, 0xFF);
    return 1;
}
