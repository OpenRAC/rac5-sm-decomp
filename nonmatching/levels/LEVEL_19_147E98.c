/* USA REL comparison using pinned / gnu-ee-trial.
 * LEVEL_19.REL:147E98 428/440 B, 104 different words, first +0x8.
 * Retry when the following can be checked against retail.
 * Recover the original saved-register scheduling across the preserved state word and both position copies.
 */

typedef struct Object Object;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x0C];
    int flags0C, flags10, flags14;
    char pad18[0x1C];
} ClassEntry;

typedef struct {
    char pad00[4];
    ClassEntry *entries;
    char pad08[0x37];
    unsigned char flags3F;
} ClassTable;

typedef struct {
    short index;
    unsigned char mode, far;
    Object *object;
} SweepState;

typedef struct { char record[0x68]; } SweepEntry;

typedef struct {
    int saved;
    char pad04[0x18];
    SweepState sweep;
    float range;
    char pad28[0x0C];
    unsigned char active;
    char pad35[3];
    Vec3 position;
    char pad44[4];
    Vec3 initialPosition;
    char pad54[0x0C];
} State;

struct Object {
    char pad00[0x20];
    Vec3 position;
    char pad2C[0x14];
    ClassTable *classes;
    unsigned char classIndex;
    char pad45[0x13];
    State *state;
    char pad5C[8];
    unsigned int flags;
};

extern ClassTable *D_001BEB54;
extern SweepEntry D_001DE578[];
extern void *memset(void *, int, unsigned int);
extern int func_0749E8(void *, void *, void *);
extern void func_086308(SweepEntry *, SweepState *, Vec4 *, Vec4 *, unsigned int);

int func_147E98(Object *object)
{
    State *state = object->state;
    int saved = state->saved;
    ClassTable *classes;
    ClassEntry *entry;
    unsigned int word, flags;
    Vec4 lo, hi;
    float dx, dz;
    int far;

    memset(state, 0, 0x60);
    state->saved = saved;
    state->range = 200.0f;
    state->active = 0;
    if (D_001BEB54 == 0)
        D_001BEB54 = object->classes;
    state->initialPosition.x = object->position.x;
    state->initialPosition.y = object->position.y;
    state->initialPosition.z = object->position.z;
    state->position.x = object->position.x;
    state->position.y = object->position.y;
    state->position.z = object->position.z;
    state->sweep.object = object;
    state->sweep.mode = 2;
    state->sweep.index = -1;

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
    flags |= 0x10;
    if (func_0749E8(&lo, &hi, state->sweep.object)) {
        dx = hi.x - lo.x;
        dz = hi.z - lo.z;
        far = dx > 8.0f || dz > 8.0f;
        state->sweep.far = far;
        func_086308(&D_001DE578[far], &state->sweep, &lo, &hi, flags);
    }
    return 1;
}
