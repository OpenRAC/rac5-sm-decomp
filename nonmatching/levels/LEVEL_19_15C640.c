/* USA REL comparison using pinned / gnu-ee-trial.
 * LEVEL_19.REL:15C640 552/600 B, 142 different words, first +0x4.
 * Retry when the following can be checked against retail.
 * Compare the independent offset-resolution results and the placement of the random draw.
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
    int reference, related;
} Holder;

typedef struct {
    SweepHandle sweep;
    Vec3 previousPosition;
    Object *previousObject;
    int sound;
    int count;
    float delay, initialY;
    int pending;
    unsigned char byte3C, byte3D;
} State;

struct Object {
    char pad00[0x20];
    Vec4 axis2, position;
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

extern char *D_001B5A24;
extern Object *D_001BF01C;
extern SweepEntry D_001DE578[];
extern unsigned int func_1135A8(void);
extern int func_0749E8(void *, void *, void *);
extern void func_086608(SweepEntry *, SweepHandle *, Vec4 *, Vec4 *, unsigned int);
extern int func_11E3B8(unsigned int, unsigned int);
extern int rand(void);
extern void func_11E2E8(float, float, int);
extern void func_15D2A8(Object *, int, int);

int func_15C640(Object *object)
{
    Holder *holder;
    State *state;
    int offset;
    ClassTable *classes;
    ClassEntry *entry;
    unsigned int word, flags;
    Vec4 lo, hi;
    float dx, dz;
    int far;

    if (func_1135A8() - 1u <= 1)
        return -1;

    holder = (Holder *)object->init;
    offset = holder->reference;
    if (offset)
        holder->reference = (int)(D_001B5A24 + offset);
    if (!offset || !holder->related)
        return 0;
    holder->related = (int)(D_001B5A24 + holder->related);
    state = object->state;
    state->sweep.mode = 2;
    state->sweep.object = object;
    state->sweep.pending = 0;
    state->sweep.handle = 0;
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
    if (func_0749E8(&lo, &hi, object)) {
        dx = hi.x - lo.x;
        dz = hi.z - lo.z;
        if (dx > 8.0f || dz > 8.0f)
            far = 1;
        else
            far = 0;
        state->sweep.far = far;
        func_086608(&D_001DE578[far], &state->sweep, &lo, &hi, flags);
    }

    state->previousPosition.x = object->axis2.x;
    state->previousPosition.y = object->axis2.y;
    state->previousPosition.z = object->axis2.z;
    state->previousObject = D_001BF01C;
    D_001BF01C = object;
    state->sound = func_11E3B8(object->classIndex, 4);
    state->count = 0;
    state->initialY = object->position.y;
    state->delay = (float)rand() * (1.0f / 2147483648.0f) * 60.0f;
    state->byte3C = 0;
    state->byte3D = 0;
    state->pending = 0;
    func_11E2E8(0.0f, 3.0f, state->sound);
    func_15D2A8(object, 0, 1);
    return 1;
}
