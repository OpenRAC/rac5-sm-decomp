/* RAC5 role
 * Symbol: func_18AA38
 * Name: UpdateDoorTarget
 * Kind: descriptive
 * Subsystem: Objects / Level01DoorTarget
 * Confidence: high
 * Behavior: Updates a door target. State 0 waits until the linked object has
 *   flag 2 or 4, then enters state 1 and starts the sound of D_002085B4. In
 *   state 1 it runs one or two spring steps (at most two per frame, depending
 *   on the frame time) that bring the speed at 8 toward one third, lowers the
 *   height by that speed and refreshes the bounds in the region table; when
 *   the total movement reaches 6.4 it stops exactly there and enters state 2.
 *   It returns nothing.
 * Evidence: It is the update callback of the original class
 *   Level01DoorTarget. D_001EF29C times 60 gives the number of steps,
 *   D_00223050 holds stiffness, damping and speed limit, func_081D90 computes
 *   the bounds and func_095570 registers them in D_0022F6F8.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x18BE80
 */

/* LEVEL_01.REL:0x18BE80 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Obj Obj;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0xC];
    int w_0C;
    int w_10;
    int w_14;
    char pad_18[0x1C];
} Variant;

typedef struct {
    char pad_00[4];
    Variant *variants_04;
    char pad_08[0x37];
    unsigned char kind_3F;
} ObjClass;

typedef struct Node {
    struct Node *next_00;
    char pad_04[0xB];
    unsigned char region_0F;
    Obj *object_10;
    struct Node *back_14;
} Node;

typedef struct {
    Obj *linked_00;
    float moved_04;
    float speed_08;
    float accel_0C;
} Door;

struct Obj {
    char pad_00[0x34];
    float y_34;
    char pad_38[8];
    ObjClass *class_40;
    unsigned char variant_44;
    unsigned char state_45;
    char pad_46[0xE];
    Door *door_54;
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
};

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSettings;

typedef struct {
    char pad_00[0x14];
    float f_14;
    float f_18;
    float f_1C;
    float f_20;
} Sound;

typedef struct {
    char pad_00[0x68];
} Region;

extern float D_001EF29C;
extern Sound *D_002085B4;
extern SpringSettings D_00223050;
extern Region D_0022F6F8[];

extern void func_0809D0(Obj *o, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char prio, int b0, float f0, float f1, float f2, float f3);
extern int func_081D90(Vec4 *lo, Vec4 *hi, Obj *o);
extern void func_095570(Region *region, Node *node, Vec4 *lo, Vec4 *hi, unsigned int flags);

static __inline__ int *Min(int *a, int *b)
{
    return (*a < *b) ? a : b;
}

static __inline__ void StepSpring(float *pos, float *vel, float target, SpringSettings *s)
{
    float stiffness = s->stiffness;
    float damping = s->damping;
    float limit = s->limit;
    int most = 2;
    int wanted = (int)(D_001EF29C * 59.998802f);
    int steps = *Min(&wanted, &most);
    int i;

    for (i = 0; i < steps; i++) {
        *vel = (target - *pos) * stiffness - *vel * damping;
        if (*vel > limit) {
            *vel = limit;
        } else if (*vel < -limit) {
            *vel = -limit;
        }
        *pos += *vel;
    }
}

static __inline__ unsigned int GetFlags(Obj *o)
{
    ObjClass *c = o->class_40;
    Variant *v = &c->variants_04[o->variant_44];
    unsigned int flags = o->flags_64;
    unsigned int bits = (flags & 0x1420) | 1;

    if (v->w_0C != 0) {
        bits |= 0x80;
    }
    if (v->w_10 != 0) {
        bits |= 0x100;
    }
    if (v->w_14 != 0) {
        bits |= 0x200;
    }
    if (c->kind_3F == 1) {
        bits |= 0x800;
    }
    if ((flags >> 3) & 1) {
        bits |= 0x400;
    }
    return bits;
}

static __inline__ int IsLarge(float dx, float dz)
{
    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void Unlink(Node *n)
{
    if (n->back_14 != 0) {
        n->back_14->next_00 = n->next_00;
        if (n->next_00 != 0) {
            n->next_00->back_14 = n->back_14;
        }
        n->back_14 = 0;
    }
}

static __inline__ void Attach(Node *node, int index, Vec4 *lo, Vec4 *hi, unsigned int flags)
{
    int region = index;

    Unlink(node);
    node->region_0F = index;
    func_095570(&D_0022F6F8[region], node, lo, hi, flags);
}

static __inline__ void UpdateBounds(Node *node, unsigned int flags)
{
    Vec4 lo;
    Vec4 hi;

    if (func_081D90(&lo, &hi, node->object_10)) {
        float dx = hi.x - lo.x;
        float dz = hi.z - lo.z;
        int region = IsLarge(dx, dz);

        Attach(node, region, &lo, &hi, flags);
    } else {
        Unlink(node);
    }
}

void func_18AA38(Obj *o)
{
    Door *door = o->door_54;

    switch (o->state_45) {
    case 0:
        if (door->linked_00->flags_64 & 6) {
            o->state_45 = 1;
            if (D_002085B4 != 0) {
                func_0809D0(o, D_002085B4, 0, 0, 0, 0, 0, 1, D_002085B4->f_14, D_002085B4->f_18, D_002085B4->f_1C, D_002085B4->f_20);
            }
        }
        break;
    case 1: {
        float step;
        float moved;

        StepSpring(&door->speed_08, &door->accel_0C, (0.33333334f * STEP), &D_00223050);
        step = door->speed_08;
        moved = door->moved_04 + step;
        door->moved_04 = moved;
        if (moved >= 6.4f) {
            o->state_45 = 2;
            step -= moved - 6.4f;
        }
        o->y_34 -= step;
        UpdateBounds(o->node_58, GetFlags(o));
        break;
    }
    }
}
