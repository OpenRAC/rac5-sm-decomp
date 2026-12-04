/* USA REL comparison using pinned / gnu-ee-trial.
 * LEVEL_22.REL:115C48 476/460 B, 115 different words, first +0x4.
 * LEVEL_23.REL:13D000 476/460 B, 115 different words, first +0x4.
 * Retry when the following can be checked against retail.
 * Recover the flags/sweep-handle lifetimes and verified data bindings in both modules.
 */

typedef struct Object Object;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x0C];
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
    int counter;
} SweepState;

typedef struct {
    char pad00[0x74];
    SweepState sweep;
    char pad8C[0x18];
    unsigned char alternate;
    char padA5[3];
    int pending;
} State;

typedef struct {
    char pad00[0x0C];
    unsigned char mode;
} InitData;

struct Object {
    char pad00[0x40];
    ClassTable *classes;
    unsigned char classIndex, mode;
    char pad46[0x0E];
    InitData *init;
    State *state;
    char pad5C[8];
    unsigned int flags;
};

typedef struct { char record[0x68]; } SweepEntry;

extern SweepEntry D_001812F8[];
extern int func_1312C8(unsigned int);
extern int func_0742F0(void *, void *, void *);
extern void func_086340(SweepEntry *, SweepState *, Vec4 *, Vec4 *, unsigned int);
extern void func_116588(char *, int, unsigned char);

int func_115C48(Object *object)
{
    InitData *init;
    State *state;
    ClassEntry *entry;
    ClassTable *classes;
    SweepState *sweep;
    unsigned int word, flags;
    Vec4 lo, hi;
    float dx, dz;
    int far;

    if (object == 0)
        return 0;

    init = object->init;
    state = object->state;
    if (init == 0 || state == 0)
        return 0;

    state->alternate = object->classes->entries[object->classIndex].key != 0x9DFC8F1Du;
    sweep = &state->sweep;
    if (!func_1312C8(init->mode))
        return -1;

    sweep->object = object;
    sweep->mode = 2;
    sweep->counter = 0;
    sweep->handle = 0;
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

    if (func_0742F0(&lo, &hi, sweep->object)) {
        dx = hi.x - lo.x;
        dz = hi.z - lo.z;
        far = dx > 8.0f || dz > 8.0f;
        sweep->far = far;
        func_086340(&D_001812F8[far], sweep, &lo, &hi, flags);
    }
    state->pending = 0;
    if (state->alternate)
        func_116588((char *)object, object->mode, 1);
    else
        func_116588((char *)object, object->mode, 0);
    return 1;
}
