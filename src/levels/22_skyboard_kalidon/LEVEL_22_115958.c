/* RAC5 role
 * Symbol: func_115958
 * Name: AirRacePropActivate
 * Kind: descriptive
 * Subsystem: Skyboard race / Props
 * Confidence: high
 * Behavior: Activation callback of an air race prop. Returns -1 after
 *   clearing the pending field when the lookup on the first byte of the init
 *   data fails. Otherwise it resets the sweep state, registers bounds with
 *   flags built from the class entry and the object flags when the class asks
 *   for collision, and sets object flag 0x800000 when a matrix axis is longer
 *   than about one unit. Returns 1.
 * Evidence: The class callback table names this slot AirRaceProp::activate.
 *   func_0742F0 fills the two bounds corners and func_086340 registers them in
 *   one of two pools at D_001812F8, the second one when the box is wider than
 *   8 in x or z. The meaning of flag 0x800000 is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x115958; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x115958 */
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
    int handle;
    char pad04[0x0A];
    unsigned char mode, far;
    Object *object;
    int pending;
} SweepHandle;

typedef struct { char record[0x68]; } SweepEntry;
typedef SweepHandle State;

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

extern SweepEntry D_001812F8[];
extern int func_1312C8(unsigned int);
extern int func_0742F0(void *, void *, void *);
extern void func_086340(SweepEntry *, SweepHandle *, Vec4 *, Vec4 *, unsigned int);

static __inline__ float lengthSquared(const Vec4 *axis)
{
    return axis->x * axis->x + axis->y * axis->y + axis->z * axis->z;
}

int func_115958(Object *object)
{
    State *state = object->state;
    ClassTable *classes;
    ClassEntry *entry;
    unsigned int word, flags;
    Vec4 lo, hi;
    float dx, dz;
    int far;

    if (!func_1312C8(*(unsigned char *)object->init)) {
        state->pending = 0;
        return -1;
    }

    state->object = object;
    state->mode = 2;
    state->pending = 0;
    state->handle = 0;
    entry = (ClassEntry *)(object->classIndex * sizeof(ClassEntry) + (int)object->classes->entries);
    if (entry->flags14 || entry->flags0C) {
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
        if (func_0742F0(&lo, &hi, object)) {
            dx = hi.x - lo.x;
            dz = hi.z - lo.z;
            if (dx > 8.0f || dz > 8.0f)
                far = 1;
            else
                far = 0;
            state->far = far;
            func_086340(&D_001812F8[far], state, &lo, &hi, flags);
        }
    }
    if (lengthSquared(&object->axis0) > 1.01f ||
        lengthSquared(&object->axis1) > 1.01f ||
        lengthSquared(&object->axis2) > 1.01f)
        object->flags |= 0x800000;
    return 1;
}
