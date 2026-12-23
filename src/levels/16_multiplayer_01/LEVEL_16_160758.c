/* RAC5 role
 * Symbol: func_160758
 * Name: SetMutantPhase
 * Kind: descriptive
 * Subsystem: Moby / Mutant
 * Confidence: high
 * Behavior: Changes the phase of a mutant when the new phase differs from
 *   the old one. It clears a timer or a flag that belongs to the old phase,
 *   starts the animation of the new phase with a short blend, resets the
 *   values that phase uses, and in two phases files the collision proxy again
 *   with other flags. It then stores the new phase in the object.
 * Evidence: MutantActivate at LEVEL_16:0x15F9E8 calls it with the object,
 *   its phase and the new phase. func_06FCA8 starts an animation, func_0748A0
 *   gives the box of the object and func_086158 adds the proxy to one of the
 *   two pools of D_001DE3F8. In phase 2 the animation depends on whether the
 *   target is more than 8 units away. The meaning of the phase numbers is
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x160758; one complete USA placement
 */

/* LEVEL_16.REL:0x160758 */
typedef struct Mutant Mutant;
typedef struct State State;
typedef struct Node Node;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Transform;

typedef struct {
    char pad00[0xC];
    int flag80, flag100, flag200;
    char pad18[0x1C];
} ClassEntry;

typedef struct {
    char pad00[4];
    ClassEntry *entries;
    char pad08[0x37];
    unsigned char mode;
} Class;

typedef struct {
    char pad00[8];
    float speed;
} Controller;

struct Node {
    Node *next;
    char pad04[0xA];
    unsigned char kind, pool;
    Mutant *owner;
    Node *previous;
};

struct State {
    Transform transform;
    char pose[0x44];
    Node node;
    float range;
    float turn;
    Mutant *target;
    char padA8[4];
    int timer_ac;
    char padB0[4];
    float start_b4;
    char padB8[0x14];
    unsigned char flag_cc;
    unsigned char flag_cd;
    unsigned char saved_phase;
};

struct Mutant {
    Transform transform;
    Class *cls;
    unsigned char class_index, phase;
    char pad46[2];
    Controller *controller;
    char pad4C[0xC];
    State *state;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    char bytes[0x68];
} Pool;

extern Pool D_001DE3F8[];
extern int func_0748A0(void *lo, void *hi, void *object);
extern void func_086158(Pool *pool, Node *node, Vec4 *lo, Vec4 *hi, unsigned int flags);
extern void func_06FCA8(Mutant *object, unsigned int animation, float blend, int c, int d, float start);
extern int func_06FE10(Mutant *object);
extern int func_06FDC0(Mutant *object);
extern void func_1618B8(Mutant *object);

static __inline__ float DistanceSquared(const Vec4 *a, const Vec4 *b)
{
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    float dz = b->z - a->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ unsigned int ProxyFlags(Mutant *o)
{
    Class *cls = o->cls;
    ClassEntry *entry = &cls->entries[o->class_index];
    unsigned int base = o->flags & 0x1420;
    unsigned int alt = base | 1;
    unsigned int flags = base | 0x81;

    if (entry->flag80 == 0)
        flags = alt;
    if (entry->flag100 != 0)
        flags |= 0x100;
    if (entry->flag200 != 0)
        flags |= 0x200;
    if (cls->mode == 1)
        flags |= 0x800;
    if ((o->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ int IsFar(const Vec4 *a, const Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void RemoveProxy(Node *node)
{
    if (node->previous) {
        node->previous->next = node->next;
        if (node->next)
            node->next->previous = node->previous;
        node->previous = 0;
    }
}

static __inline__ void FileProxy(Node *node, Vec4 *lo, Vec4 *hi, int far, unsigned int flags)
{
    RemoveProxy(node);
    node->pool = far;
    func_086158(&D_001DE3F8[far], node, lo, hi, flags);
}

static __inline__ void MoveProxy(Node *node, unsigned int flags)
{
    Vec4 lo;
    Vec4 hi;

    if (func_0748A0(&lo, &hi, node->owner))
        FileProxy(node, &lo, &hi, IsFar(&lo, &hi), flags);
    else
        RemoveProxy(node);
}

void func_160758(Mutant *object, unsigned char old_phase, unsigned char phase)
{
    State *state;

    if (old_phase == phase)
        return;
    state = object->state;
    switch (old_phase) {
    case 3:
        state->timer_ac = 0;
        break;
    case 10:
        state->flag_cd = 0;
        break;
    }
    switch (phase) {
    case 0:
        if (old_phase == 2)
            func_06FCA8(object, 7, 0.15f, 0, 1, 0.0f);
        else
            func_06FCA8(object, 1, 0.15f, 0, 1, 0.0f);
        break;
    case 2:
        if (state->target && DistanceSquared(&state->transform.position, &state->target->transform.position) > 64.0f)
            func_06FCA8(object, 4, 0.15f, 0, 1, 0.0f);
        else
            func_06FCA8(object, 9, 0.15f, 0, 1, 0.0f);
        MoveProxy(&state->node, ProxyFlags(object) | 0x10);
        break;
    case 3:
        func_06FCA8(object, 0, 0.15f, 0, 1, 0.0f);
        state->flag_cc = 0;
        object->controller->speed = 1.6f;
        break;
    case 4:
        if (!func_06FE10(object))
            func_06FCA8(object, 1, 0.15f, 0, 1, 0.0f);
        break;
    case 5:
    case 6:
        func_06FCA8(object, 1, 0.15f, 0, 1, 0.0f);
        break;
    case 7:
        func_06FCA8(object, 1, 0.15f, 0, 1, 0.0f);
        func_1618B8(object);
        break;
    case 8:
        state->start_b4 = 0.0f;
        func_06FCA8(object, 6, 0.15f, 0, 1, state->start_b4);
        break;
    case 10: {
        int slot = func_06FDC0(object);

        if (slot == 3 || slot == 4)
            func_06FCA8(object, 3, 0.15f, 0, 1, 0.0f);
        else
            func_06FCA8(object, 4, 0.15f, 0, 1, 0.0f);
        state->flag_cc = 0;
        break;
    }
    case 11:
        func_06FCA8(object, 8, 0.4f, 0, 1, 0.0f);
        MoveProxy(&state->node, ProxyFlags(object) | 8);
        break;
    }
    object->phase = phase;
}
