/* RAC5 role
 * Symbol: func_155658
 * Name: CablePieceActivate
 * Kind: descriptive
 * Subsystem: Multiplayer level 03 / Cable piece
 * Confidence: high
 * Behavior: Resolves the level object named by the first word of the
 *   initializer, storing its address back, and returns 0 when there is none.
 *   It fills the sweep record of the object state, builds the sweep flags from
 *   the class entry and object flags, and registers the bounding box in one of
 *   two tables depending on whether it is more than 8 units wide or deep. It
 *   then selects variant 1 for two class keys, copies two values of the
 *   variant record into the state, sets object flag 0x20 and the byte at 0x76,
 *   and returns 1.
 * Evidence: This is the activate slot of the LevelMP03CablePiece class.
 *   func_073F50 fills the two corner vectors and func_0857A0 receives the
 *   entry of D_001DE778 with the flags. The meaning of the two values at 0xA0
 *   and 0x98 of the model record is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x155658; one complete USA placement
 */

/* LEVEL_18.REL:0x155658 */
typedef struct Object Object;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x98];
    float value98;
    char pad9C[4];
    float valueA0;
    char padA4[0x54];
} ModelData;

typedef struct {
    char pad00[0x0C];
    ModelData *records;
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
    state->valueA0 = object->classes->entries[object->classIndex].model->records[state->variant].valueA0;
    state->value98 = object->classes->entries[object->classIndex].model->records[state->variant].value98;
    object->byte76 = D_001BF0C4;
    object->flags |= 0x20;
    return 1;
}
