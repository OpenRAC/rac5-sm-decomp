/* RAC5 role
 * Symbol: func_13D000
 * Name: AirRaceRingsActivate
 * Kind: descriptive
 * Subsystem: Actors / Air race rings
 * Confidence: high
 * Behavior: Activation callback of the air race ring class. It records
 *   whether the object's class entry key differs from 0x9DFC8F1D, returns -1
 *   when func_17DFA8 rejects the mode byte of its init data, and otherwise
 *   initialises the grid node in its state. It builds a flag word from the
 *   object and class entry, and when bounds are found it files the node in
 *   region 0 or 1 of D_001FCB78 depending on whether an extent exceeds 8
 *   units. It ends by calling func_13D940 with the variant flag and returns 1,
 *   or 0 when the object or its data is missing.
 * Evidence: The class table names this slot AirRaceRings::activate.
 *   func_078CC8 supplies the bounds and func_08AF90 receives the region entry,
 *   the node, the bounds and the flags; the meaning of the single flag bits is
 *   still unknown.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x13D000; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x13D000 */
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

extern SweepEntry D_001FCB78[];
extern int func_17DFA8(unsigned int);
extern int func_078CC8(void *, void *, void *);
extern void func_08AF90(SweepEntry *, SweepState *, Vec4 *, Vec4 *, unsigned int);
extern void func_13D940(char *, int, unsigned char);

static __inline__ int IsFar(Vec4 *lo, Vec4 *hi)
{
    float dx = hi->x - lo->x;
    float dz = hi->z - lo->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InitSweep(SweepState *sweep, Object *object)
{
    sweep->object = object;
    sweep->mode = 2;
    sweep->counter = 0;
    sweep->handle = 0;
}

static __inline__ void InsertSweep(SweepState *sweep, Vec4 *lo, Vec4 *hi, unsigned int flags, int far)
{
    sweep->far = far;
    func_08AF90(&D_001FCB78[far], sweep, lo, hi, flags);
}

int func_13D000(Object *object)
{
    InitData *init;
    State *state;
    ClassEntry *entry;
    SweepState *sweep;
    unsigned int flags;
    Vec4 lo;
    Vec4 hi;

    if (object == 0)
        return 0;
    init = object->init;
    state = object->state;
    if (init == 0 || state == 0)
        return 0;

    state->alternate = object->classes->entries[object->classIndex].key != 0x9DFC8F1D;
    if (!func_17DFA8(init->mode))
        return -1;

    sweep = &state->sweep;
    InitSweep(sweep, object);
    entry = &object->classes->entries[object->classIndex];
    flags = (object->flags & 0x1420) | 1;
    if (entry->flags0C)
        flags |= 0x80;
    if (entry->flags10)
        flags |= 0x100;
    if (entry->flags14)
        flags |= 0x200;
    if (object->classes->flags3F == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;
    if (func_078CC8(&lo, &hi, sweep->object))
        InsertSweep(sweep, &lo, &hi, flags, IsFar(&lo, &hi));
    state->pending = 0;
    if (state->alternate)
        func_13D940((char *)object, object->mode, 1);
    else
        func_13D940((char *)object, object->mode, 0);
    return 1;
}
