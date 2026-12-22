/* RAC5 role
 * Symbol: func_1AB370
 * Name: UpdateMovedObject
 * Kind: descriptive
 * Subsystem: Moby classes / MovedObject
 * Confidence: high
 * Behavior: Update callback of a moved object. In state 0 it waits until the
 *   linked object is gone, then enters state 1 and plays the configured sound.
 *   In state 1 it advances a damped spring by at most two steps and lowers the
 *   object by the resulting speed until the moved distance passes the limit of
 *   its movement profile. At the limit it enters state 2, raises its event,
 *   stops the sound and tears the object down; otherwise it refreshes its
 *   place in the collision grid.
 * Evidence: The function is the update slot of the MovedObject class. The
 *   profile is one of the 0x18-byte records at D_0023C308 selected by a byte
 *   of the object; func_088610 gives the bounding box, func_09BC40 files the
 *   node in one of the two grids at D_00246BF8 and func_082F58 tears the
 *   object down. The first word of the profile is not read here and its
 *   meaning is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1AB370; one complete USA placement
 */

/* LEVEL_02.REL:0x1AB370 */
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
    char pad_00[0x14];
    float f_14;
    float f_18;
    float f_1C;
    float f_20;
} Sound;

typedef struct {
    Obj *linked_00;
    float moved_04;
    float speed_08;
    float accel_0C;
    Sound *sound_10;
    char *voice_14;
} Mover;

struct Obj {
    char pad_00[0x34];
    float y_34;
    char pad_38[8];
    ObjClass *class_40;
    unsigned char variant_44;
    unsigned char state_45;
    unsigned char profile_46;
    char pad_47[0xD];
    Mover *mover_54;
    Node *node_58;
    int event_5C;
    char pad_60[4];
    unsigned int flags_64;
};

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSettings;

typedef struct {
    int w_00;
    float speed_04;
    float limit_08;
    SpringSettings spring_0C;
} Profile;

typedef struct {
    char pad_00[0x68];
} Region;

extern float D_00203F1C;
extern Profile D_0023C308[];
extern Region D_00246BF8[];

extern void func_0872A0(Obj *o, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char prio, int b0, float f0, float f1, float f2, float f3);
extern void func_028E70(int event);
extern void func_087408(char *voice);
extern void func_082F58(Obj *o, int notify);
extern int func_088610(Vec4 *lo, Vec4 *hi, Obj *o);
extern void func_09BC40(Region *region, Node *node, Vec4 *lo, Vec4 *hi, unsigned int flags);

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
    int wanted = (int)(D_00203F1C * 59.998802185058594f);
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
    func_09BC40(&D_00246BF8[region], node, lo, hi, flags);
}

static __inline__ void UpdateBounds(Node *node, unsigned int flags)
{
    Vec4 lo;
    Vec4 hi;

    if (func_088610(&lo, &hi, node->object_10)) {
        float dx = hi.x - lo.x;
        float dz = hi.z - lo.z;
        int region = IsLarge(dx, dz);

        Attach(node, region, &lo, &hi, flags);
    } else {
        Unlink(node);
    }
}

void func_1AB370(Obj *o)
{
    Mover *mover = o->mover_54;
    Node *node = o->node_58;

    switch (o->state_45) {
    case 0:
        if (mover->linked_00->flags_64 & 6) {
            o->state_45 = 1;
            if (mover->sound_10 != 0) {
                func_0872A0(o, mover->sound_10, (void **)&mover->voice_14, 0, 0, 0, 0, 1, mover->sound_10->f_14,
                            mover->sound_10->f_18, mover->sound_10->f_1C, mover->sound_10->f_20);
            }
        }
        break;
    case 1: {
        Profile *profile = &D_0023C308[o->profile_46];
        float step;

        StepSpring(&mover->speed_08, &mover->accel_0C, profile->speed_04, &profile->spring_0C);
        step = mover->speed_08;
        mover->moved_04 += step;
        if ((profile->limit_08 > 0.0f && mover->moved_04 >= profile->limit_08)
            || (profile->limit_08 < 0.0f && mover->moved_04 <= profile->limit_08)) {
            o->state_45 = 2;
            func_028E70(o->event_5C);
            func_087408(mover->voice_14);
            func_082F58(o, 1);
        } else {
            o->y_34 -= step;
            UpdateBounds(node, GetFlags(o));
        }
        break;
    }
    }
}
