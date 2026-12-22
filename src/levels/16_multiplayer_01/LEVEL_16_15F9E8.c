/* RAC5 role
 * Symbol: func_15F9E8
 * Name: MutantActivate
 * Kind: descriptive
 * Subsystem: Moby / Mutant
 * Confidence: high
 * Behavior: Starts a mutant: clears its 0xD0-byte state, copies the object's
 *   transform into it and makes the forward, right and up axes unit length and
 *   perpendicular. It registers the collision proxy with flags built from the
 *   class record, installs the update callback, sets a timer and two behavior
 *   bits, then picks the first phase: 7 when the ground test at the position
 *   succeeds, 5 when floor is found below, 6 otherwise. It keeps the resulting
 *   phase and always returns 1.
 * Evidence: The class callback table names Mutant::activate. func_0748A0
 *   returns the two corners of the object's box, whose x and z extent above
 *   8.0 selects the second pool of D_001DE3F8 for func_086158; func_161D98
 *   becomes the controller's update callback; func_160758 receives the object,
 *   its phase and the new phase. The meaning of the phase numbers and of the
 *   bits written to the behavior word is unknown.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x15F9E8; one complete USA placement
 */

/* LEVEL_16.REL:0x15F9E8 */
typedef struct Mutant Mutant;
typedef struct State State;
typedef struct Node Node;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float normal[3];
    unsigned short flags, part;
    void *owner;
    unsigned int kind;
    char pad18[8];
} FloorHit;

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
    char pad00[0xDC];
    void (*update)(Mutant *);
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
    char padA0[0x2E];
    unsigned char saved_phase, padCF;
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
    char pad68[0xF];
    unsigned char timer;
    unsigned int behavior;
};

typedef struct {
    char bytes[0x68];
} Pool;

extern Pool D_001DE3F8[];
extern void *memset(void *out, int value, unsigned int size);
extern float sqrtf(float square);
extern int func_0748A0(void *lo, void *hi, void *object);
extern void func_086158(Pool *pool, Node *node, Vec4 *lo, Vec4 *hi, unsigned int flags);
extern void func_186C20(void *pose, Transform *transform, int mode);
extern void func_1618B8(Mutant *object);
extern void func_161D98(Mutant *object);
extern int func_013A40(Vec4 *position, float *hit, int check, float offset);
extern int func_01E480(float distance, float *hit, FloorHit *detail, Vec4 *start, int flags, int mode);
extern void func_160758(Mutant *object, int phase, int mode);
extern void func_1618D0(Mutant *object);

static __inline__ float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Normalize(Vec4 *v)
{
    float square = Dot(v, v);

    if (!(square < 2.384185791015625e-7f)) {
        float scale = 1.0f / Sqrt(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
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

static __inline__ void InitProxy(Node *node, Mutant *o, int kind)
{
    node->kind = kind;
    node->owner = o;
    node->previous = 0;
    node->next = 0;
}

static __inline__ void AddProxy(Node *node, unsigned int flags)
{
    Vec4 lo;
    Vec4 hi;

    if (func_0748A0(&lo, &hi, node->owner) != 0) {
        int far = IsFar(&lo, &hi);

        node->pool = far;
        func_086158(&D_001DE3F8[far], node, &lo, &hi, flags);
    }
}

static __inline__ void CopyPosition(Vec4 *out, const Vec4 *value)
{
    out->x = value->x;
    out->y = value->y;
    out->z = value->z;
}

int func_15F9E8(Mutant *object)
{
    State *state = object->state;

    memset(state, 0, sizeof(*state));
    state->range = 100.0f;
    state->transform.forward.x = object->transform.forward.x;
    state->transform.forward.y = object->transform.forward.y;
    state->transform.forward.z = object->transform.forward.z;
    state->transform.forward.w = object->transform.forward.w;
    state->transform.right.x = object->transform.right.x;
    state->transform.right.y = object->transform.right.y;
    state->transform.right.z = object->transform.right.z;
    state->transform.right.w = object->transform.right.w;
    state->transform.up.x = object->transform.up.x;
    state->transform.up.y = object->transform.up.y;
    state->transform.up.z = object->transform.up.z;
    state->transform.up.w = object->transform.up.w;
    state->transform.position.x = object->transform.position.x;
    state->transform.position.y = object->transform.position.y;
    state->transform.position.z = object->transform.position.z;
    state->transform.position.w = object->transform.position.w;
    Normalize(&state->transform.forward);
    Cross(&state->transform.right, &state->transform.up, &state->transform.forward);
    state->transform.right.w = 0.0f;
    Normalize(&state->transform.right);
    Cross(&state->transform.up, &state->transform.forward, &state->transform.right);
    state->transform.up.w = 0.0f;
    InitProxy(&state->node, object, 2);
    AddProxy(&state->node, ProxyFlags(object) | 0x10);
    func_186C20(state->pose, &state->transform, 0);
    func_1618B8(object);
    object->controller->update = func_161D98;
    object->timer = 0x40;
    object->behavior = (object->behavior & 0xFFF0FFFFu) | 0x20000u;
    if (!func_013A40(&state->transform.position, 0, 1, 0.2f)) {
        FloorHit floor;
        Vec4 start;
        float hit;

        CopyPosition(&start, &state->transform.position);
        start.y += 1.0f;
        if (func_01E480(11.0f, &hit, &floor, &start, 0x38, 0))
            func_160758(object, object->phase, 5);
        else
            func_160758(object, object->phase, 6);
    } else {
        func_160758(object, object->phase, 7);
    }
    state->saved_phase = object->phase;
    func_1618D0(object);
    return 1;
}
