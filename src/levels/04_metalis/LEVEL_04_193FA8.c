/* RAC5 role
 * Symbol: func_193FA8
 * Name: Level04CraneActivate
 * Kind: descriptive
 * Subsystem: Metalis / Crane
 * Confidence: high
 * Behavior: Adds the level data base to the two offsets of the initializer
 *   and returns 0 when either of them is zero. It then resets the crane state,
 *   builds the sweep flags from the class entry and object flags, and
 *   registers the bounding box in one of two tables depending on whether it is
 *   more than 8 units wide or deep. When func_027310 reports a value for index
 *   5 the object state is cleared. It passes the object state to func_194378,
 *   sets object flag 0x80000 and returns 1.
 * Evidence: This is the activate slot of the Level04Crane class. D_002201B4
 *   is the base added to both offsets, func_0851A0 fills the two corner
 *   vectors and func_098668 receives the entry of D_00249EF8 with the flags.
 *   What index 5 stands for is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x193FA8; one complete USA placement
 */

/* LEVEL_04.REL:0x193FA8 */
typedef struct Object Object;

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
    int w00;
    char pad04[0x0A];
    unsigned char mode, far;
    Object *object;
    int w14;
    int w18;
    int w1C;
    char pad20[0x0E];
    unsigned char b2E;
} State;

typedef struct { char record[0x68]; } SweepEntry;

struct Object {
    char pad00[0x40];
    ClassTable *classes;
    unsigned char classIndex, state45;
    char pad46[0x0E];
    int *init;
    State *state;
    char pad5C[8];
    unsigned int flags;
};

extern int D_002201B4;
extern SweepEntry D_00249EF8[];

extern int func_0851A0(void *a, void *b, void *c);
extern void func_098668(SweepEntry *, State *, Vec4 *, Vec4 *, unsigned int);
extern unsigned char func_027310(unsigned int index);
extern void func_194378(char *object, unsigned char state);

static __inline__ int Relocate(int *slot)
{
    int offset = *slot;

    if (offset == 0)
        return 0;
    *slot = D_002201B4 + offset;
    return 1;
}

int func_193FA8(Object *object)
{
    State *state;
    int *init;
    ClassTable *classes;
    ClassEntry *entry;
    unsigned int word, flags;
    Vec4 lo, hi;
    float dx, dz;
    int far;

    init = object->init;
    if (!Relocate(&init[0]))
        return 0;
    if (!Relocate(&init[1]))
        return 0;
    state = object->state;
    state->mode = 2;
    state->w1C = 0;
    state->object = object;
    state->w14 = 0;
    state->w00 = 0;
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
    if (func_0851A0(&lo, &hi, object)) {
        dx = hi.x - lo.x;
        dz = hi.z - lo.z;
        if (dx > 8.0f || dz > 8.0f)
            far = 1;
        else
            far = 0;
        state->far = far;
        func_098668(&D_00249EF8[far], state, &lo, &hi, flags);
    }
    state->w18 = 0;
    if (func_027310(5))
        object->state45 = 0;
    state->b2E = 0;
    func_194378((char *)object, object->state45);
    object->flags |= 0x80000;
    return 1;
}
