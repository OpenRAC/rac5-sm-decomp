/* USA LEVEL_16.REL:0x15F9E8.
 * 1240 bytes. The pinned route emits 1248 bytes and first differs at entry.
 * Reopen on the initialization dispatcher and the transform/bounds helpers'
 * source form. The floor sampler's third argument is a scalar flag.
 */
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

typedef union {
    struct { Vec4 lo, hi; } bounds;
    FloorHit floor;
} Query;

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
extern void func_186C20(void *pose, int transform, int mode);
extern void func_1618B8(char *object);
extern void func_161D98(Mutant *object);
extern int func_013A40(Vec4 *position, float *hit, int check, float offset);
extern int func_01E480(float distance, float *hit, FloorHit *detail, Vec4 *start, int flags, int mode);
extern void func_160758(Mutant *object, int phase, int mode);
extern void func_1618D0(Mutant *object);

static __inline__ void copy4(Vec4 *out, const Vec4 *value)
{
    out->x = value->x;
    out->y = value->y;
    out->z = value->z;
    out->w = value->w;
}

static __inline__ void normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-7f)) {
        float scale = 1.0f / sqrtf(square);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
    out->w = 0.0f;
}

int func_15F9E8(Mutant *object)
{
    State *state = object->state;
    Transform *transform = &state->transform;
    Node *node = &state->node;
    Class *cls;
    ClassEntry *entry;
    unsigned int flags;
    Query query;
    Vec4 start;
    float hit;
    unsigned char phase;

    memset(state, 0, sizeof(*state));
    state->range = 100.0f;
    copy4(&transform->forward, &object->transform.forward);
    copy4(&transform->right, &object->transform.right);
    copy4(&transform->up, &object->transform.up);
    copy4(&transform->position, &object->transform.position);
    normalize(&transform->forward);
    cross(&transform->right, &transform->up, &transform->forward);
    normalize(&transform->right);
    cross(&transform->up, &transform->forward, &transform->right);
    node->kind = 2;
    node->owner = object;
    node->previous = 0;
    node->next = 0;
    cls = object->cls;
    entry = &cls->entries[object->class_index];
    flags = (object->flags & 0x1420) | 1;
    if (entry->flag80 != 0)
        flags |= 0x80;
    if (entry->flag100 != 0)
        flags |= 0x100;
    if (entry->flag200 != 0)
        flags |= 0x200;
    if (cls->mode == 1)
        flags |= 0x800;
    if (object->flags & 8)
        flags |= 0x400;
    if (func_0748A0(&query.bounds.lo, &query.bounds.hi, node->owner)) {
        int pool = query.bounds.hi.x - query.bounds.lo.x > 8.0f ||
                   query.bounds.hi.z - query.bounds.lo.z > 8.0f;
        node->pool = pool;
        func_086158(&D_001DE3F8[pool], node, &query.bounds.lo, &query.bounds.hi, flags | 0x10);
    }
    func_186C20(state->pose, (int)transform, 0);
    func_1618B8((char *)object);
    object->controller->update = func_161D98;
    object->timer = 0x40;
    object->behavior = (object->behavior & 0xFFF0FFFFu) | 0x20000u;
    if (func_013A40(&transform->position, 0, 1, 0.2f)) {
        func_160758(object, object->phase, 7);
    } else {
        start.x = transform->position.x;
        start.y = transform->position.y + 1.0f;
        start.z = transform->position.z;
        if (func_01E480(11.0f, &hit, &query.floor, &start, 0x38, 0))
            func_160758(object, object->phase, 5);
        else
            func_160758(object, object->phase, 6);
    }
    phase = object->phase;
    state->saved_phase = phase;
    func_1618D0(object);
    return 1;
}
