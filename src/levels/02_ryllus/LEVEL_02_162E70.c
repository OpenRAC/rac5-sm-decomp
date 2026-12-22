/* RAC5 role
 * Symbol: func_162E70
 * Name: ActivateBuryBlossom
 * Kind: descriptive
 * Subsystem: Objects / BuryBlossom
 * Confidence: high
 * Behavior: Activates a bury blossom. It clears the work record, installs
 *   two callbacks in the hook table and turns five stored offsets into object
 *   addresses; the first and third are required and the function returns 0
 *   when one is missing, the others become 0 when the object has no class. It
 *   then sets the start state, marks the object, links it to its bounds record
 *   and registers the bounds in the region table entry for small or large
 *   boxes (more than 8 units wide or deep). It returns 1.
 * Evidence: It is the activate callback of the original class BuryBlossom.
 *   Offsets are relative to D_0021BD54, func_163700 enters a state,
 *   func_088610 computes the box and func_09BC40 adds it to an entry of
 *   D_00246BF8. The meaning of the state numbers and flags is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x162E70; one complete USA placement
 */

/* LEVEL_02.REL:0x162E70 */
typedef struct Actor Actor;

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
    char pad_18[0x10];
    float scale_28;
    char pad_2C[8];
} Variant;

typedef struct {
    char pad_00[4];
    Variant *variants_04;
    char pad_08[0x37];
    unsigned char kind_3F;
} ActorClass;

typedef struct {
    int required_00;
    int optional_04;
    int required_08;
    int optional_0C;
    int optional_10;
} Links;

typedef struct {
    char pad_00[0xDC];
    void (*callback_DC)(Actor *);
    void (*callback_E0)(Actor *);
} Hooks;

typedef struct Node {
    struct Node *next_00;
    char pad_04[0xA];
    unsigned char kind_0E;
    unsigned char region_0F;
    Actor *actor_10;
    struct Node **back_14;
} Node;

typedef struct {
    char pad_00[0x44];
    float value_44;
    Node node_48;
    int timers_60[5];
    unsigned char mode_74;
} Work;

struct Actor {
    char pad_00[0x40];
    ActorClass *class_40;
    unsigned char variant_44;
    unsigned char state_45;
    char pad_46[2];
    Hooks *hooks_48;
    char pad_4C[8];
    Links *links_54;
    Work *work_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0x10];
    unsigned int w_78;
};

typedef struct {
    char pad_00[0x68];
} Region;

extern int D_0021BD54;
extern Region D_00246BF8[];

extern int func_088610(Vec4 *lo, Vec4 *hi, Actor *o);
extern void func_090250(Work *w, unsigned char a, unsigned char b);
extern int func_092660(Hooks *hooks, Work *w);
extern void func_09BC40(Region *region, Node *node, Vec4 *lo, Vec4 *hi, unsigned int flags);
extern void func_163700(Actor *o, unsigned char old, unsigned char state);
extern void func_164178(Actor *o);
extern void func_1641A0(Actor *o);

static __inline__ int ResolveRequired(int *link)
{
    int offset = *link;

    if (offset == 0) {
        return 0;
    }
    *link = D_0021BD54 + offset;
    return 1;
}

static __inline__ void ResolveOptional(int *link)
{
    int offset = *link;

    if (offset != 0) {
        Actor *o = (Actor *)(D_0021BD54 + offset);

        if (o->class_40 == 0) {
            *link = 0;
        } else {
            *link = (int)o;
        }
    }
}

static __inline__ unsigned int GetFlags(Actor *o)
{
    ActorClass *c = o->class_40;
    Variant *v = &c->variants_04[o->variant_44];
    unsigned int flags = o->flags_64;
    unsigned int base = flags & 0x1420;
    unsigned int alt = base | 1;
    unsigned int bits = base | 0x81;

    if (v->w_0C == 0) {
        bits = alt;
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

static __inline__ void UpdateBounds(Node *node, unsigned int flags)
{
    Vec4 lo;
    Vec4 hi;

    if (func_088610(&lo, &hi, node->actor_10)) {
        float dx = hi.x - lo.x;
        float dz = hi.z - lo.z;
        int region = IsLarge(dx, dz);

        node->region_0F = region;
        func_09BC40(&D_00246BF8[region], node, &lo, &hi, flags);
    }
}

int func_162E70(Actor *o)
{
    Work *w = o->work_58;
    Links *links = o->links_54;
    Node *node;

    w->value_44 = 0.0f;
    w->timers_60[0] = 0;
    w->timers_60[1] = 0;
    w->timers_60[2] = 0;
    w->timers_60[3] = 0;
    w->timers_60[4] = 0;
    w->mode_74 = 0;
    func_090250(w, 3, 1);
    func_092660(o->hooks_48, w);
    o->hooks_48->callback_E0 = func_164178;
    o->hooks_48->callback_DC = func_1641A0;
    if (!ResolveRequired(&links->required_00)) {
        return 0;
    }
    if (!ResolveRequired(&links->required_08)) {
        return 0;
    }
    ResolveOptional(&links->optional_04);
    ResolveOptional(&links->optional_0C);
    ResolveOptional(&links->optional_10);
    o->w_78 = (o->w_78 & 0xFFF0FFFF) | 0x20000;
    o->class_40->variants_04[o->variant_44].scale_28 = 1.0f;
    func_163700(o, 0xFF, o->state_45);
    o->flags_64 |= 0x1000;
    node = &w->node_48;
    node->actor_10 = o;
    node->kind_0E = 2;
    node->back_14 = 0;
    node->next_00 = 0;
    UpdateBounds(node, GetFlags(o) | 0x10);
    return 1;
}
