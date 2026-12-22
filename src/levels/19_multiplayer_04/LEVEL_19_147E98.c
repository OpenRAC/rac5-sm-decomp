/* RAC5 role
 * Symbol: func_147E98
 * Name: EnemyTurretActivate
 * Kind: descriptive
 * Subsystem: Multiplayer level 04 / Enemy turret
 * Confidence: high
 * Behavior: Clears the turret state while keeping its first word, sets its
 *   range value to 200, and remembers the class table of the first turret in
 *   D_001BEB54. It stores the object position as both the aim and the home
 *   position, fills the sweep record, builds the sweep flags from the class
 *   entry and object flags, and registers the bounding box in one of two
 *   tables depending on whether it is more than 8 units wide or deep. It
 *   always returns 1.
 * Evidence: This is the activate slot of the EnemyTurret class. func_0749E8
 *   fills the two corner vectors and func_086308 receives the entry of
 *   D_001DE578 with the flags. That 200 is a range and that the two stored
 *   vectors are aim and home positions is inferred from their setup only.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x147E98; one complete USA placement
 */

/* LEVEL_19.REL:0x147E98 */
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
    unsigned short index;
    unsigned char mode, far;
    Object *object;
} SweepState;

typedef struct { char record[0x68]; } SweepEntry;

typedef struct {
    int w00;
    char pad04[0x18];
    SweepState sweep;
    float range;
    char pad28[0x0C];
    unsigned char active;
    char pad35[3];
    Vec4 aim;
    Vec4 home;
    char pad58[8];
} State;

struct Object {
    char pad00[0x20];
    Vec4 position;
    char pad30[0x10];
    ClassTable *classes;
    unsigned char classIndex;
    char pad45[0x13];
    State *state;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    ClassTable *table;
} ClassSlot;

extern ClassSlot D_001BEB54;
extern SweepEntry D_001DE578[];

extern void *memset(void *p, int c, unsigned int n);
extern int func_0749E8(void *a, void *b, void *c);
extern void func_086308(SweepEntry *, SweepState *, Vec4 *, Vec4 *, unsigned int);

static __inline__ void Copy3(Vec4 *out, Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int func_147E98(Object *object)
{
    State *state = object->state;
    SweepState *sweep;
    ClassTable *classes;
    ClassEntry *entry;
    unsigned int word, plain, flags, bits;
    Vec4 lo, hi;
    float dx, dz;
    int first;
    int far;

    first = state->w00;
    memset(state, 0, sizeof(State));
    state->w00 = first;
    state->range = 200.0f;
    state->active = 0;
    if (D_001BEB54.table == 0)
        D_001BEB54.table = object->classes;
    Copy3(&state->home, &object->position);
    Copy3(&state->aim, &object->position);
    sweep = &state->sweep;
    sweep->object = object;
    sweep->mode = 2;
    sweep->index = 0xFFFF;
    classes = object->classes;
    entry = &classes->entries[object->classIndex];
    word = object->flags;
    plain = (word & 0x1420) | 1;
    flags = (word & 0x1420) | 0x81;
    if (!entry->flags0C)
        flags = plain;
    if (entry->flags10)
        flags |= 0x100;
    if (entry->flags14)
        flags |= 0x200;
    if (classes->flags3F == 1)
        flags |= 0x800;
    if ((word >> 3) & 1)
        flags |= 0x400;
    bits = flags | 0x10;
    if (func_0749E8(&lo, &hi, sweep->object)) {
        dx = hi.x - lo.x;
        dz = hi.z - lo.z;
        if (dx > 8.0f || dz > 8.0f)
            far = 1;
        else
            far = 0;
        sweep->far = far;
        func_086308(&D_001DE578[far], sweep, &lo, &hi, bits);
    }
    return 1;
}
