/* RAC5 role
 * Symbol: func_1671F8
 * Name: UpdateGrabAndBreak
 * Kind: descriptive
 * Subsystem: Dreamtime / Enemy behaviour
 * Confidence: medium
 * Behavior: State callback of an object that moves toward the target of its
 *   order with a damped speed while turning to the direction of the target,
 *   and refreshes its node in the collision tree. It then runs six steps:
 *   reach, hold the found object, break it or release the prop of the order,
 *   look for the next object to hold, hold it, and break it again. A waiting
 *   order ends the state through func_166550 and the function returns 1,
 *   otherwise it returns 0.
 * Evidence: The movement part and the called helpers are those of the
 *   neighbour LEVEL_07:167B10. func_168310 reports the hit object above a
 *   position, func_16AEE8 breaks the held object, and the step byte at 0x46
 *   with the timer at 0x70 drives the sequence. What the object is on screen
 *   is not confirmed.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x168528
 */

/* LEVEL_07.REL:0x168528 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Object Object;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad00[0xC];
    int field_0C;
    int field_10;
    int field_14;
    char pad18[0x1C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x37];
    unsigned char kind;
} Class;

typedef struct Node {
    struct Node *next;
    char pad04[8];
    unsigned short short_flags;
    char pad0E;
    unsigned char tree;
    Object *owner;
    struct Node *previous;
} Node;

typedef struct {
    char pad00[0x64];
    int flags;
} Prop;

typedef struct {
    char pad00[8];
    Object *target;
    char pad0C[4];
    Prop *prop;
} Config;

typedef struct {
    Node node;
    char pad018[0x88];
    float grab_point[3];
    Vec3 start_forward;
    float distance;
    float speed;
    float speed_velocity;
    Config *config;
    Config *pending;
    char pad0CC[0xC];
    Object *held;
    char pad0DC[0x34];
    unsigned char holding;
    char pad111;
    unsigned char field_112;
} State;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Class *type;
    unsigned char part;
    unsigned char mode;
    unsigned char step;
    char pad47[0x11];
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    char data[0x68];
} Tree;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSettings;

extern float D_0020359C;
extern SpringSettings D_002209C8;
extern const Vec4 D_0022CB88;
extern Tree D_00244FF8[];

extern float sqrtf(float x);
extern int func_083F28(Vec4 *low, Vec4 *high, Object *object);
extern void func_0973F8(Tree *tree, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_166E38(Object *object);
extern void func_166550(Object *object);
extern void func_1671C0(Object *object, void *value);
extern int func_168310(Object *object, Object **found);
extern void func_1683E8(Object *object, State *state, Object *held);
extern int func_1684E0(Object *object, State *state);
extern void func_168528(Object *object, State *state, float *point, Object *held);
extern void func_16AEE8(Object *object, State *state, Object *held);

static __inline__ int *MinInt(int *a, int *b)
{
    return *a < *b ? a : b;
}

static __inline__ void Spring(float *value, float target, float *velocity, float stiffness, float damping, float limit)
{
    int maximum = 2;
    int frames = (int)(D_0020359C * 59.998802185058594f);
    int count = *MinInt(&frames, &maximum);
    int i;

    for (i = 0; i < count; i++) {
        float next = (target - *value) * stiffness - *velocity * damping;

        *velocity = next;
        if (next > limit)
            *velocity = limit;
        else if (next < -limit)
            *velocity = -limit;
        *value += *velocity;
    }
}

static __inline__ void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(Vec4 *out, const Vec4 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

static __inline__ float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale(Vec4 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec4 *v)
{
    float squared = Dot(v, v);

    if (squared < 2.3841858e-07f)
        return;
    Scale(v, 1.0f / sqrtf(squared));
}

static __inline__ float Smooth(const float *a, const float *b, float t)
{
    if (t <= 0.0001f)
        return *a;
    if (t >= 0.999f)
        return *b;
    return (*b - *a) * (t * t * -2.0f * t + t * t * 3.0f) + *a;
}

static __inline__ void SmoothVector(Vec4 *out, const Vec4 *a, const Vec3 *b, float t)
{
    out->x = Smooth(&a->x, &b->x, t);
    out->y = Smooth(&a->y, &b->y, t);
    out->z = Smooth(&a->z, &b->z, t);
}

static __inline__ unsigned int NodeFlags(const Object *object)
{
    const Part *part = &object->type->parts[object->part];
    unsigned int base = object->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (part->field_0C == 0)
        flags = plain;
    if (part->field_10 != 0)
        flags |= 0x100;
    if (part->field_14 != 0)
        flags |= 0x200;
    if (object->type->kind == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ int IsLarge(const Vec4 *low, const Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Unlink(Node *node)
{
    if (node->previous != 0) {
        node->previous->next = node->next;
        if (node->next != 0)
            node->next->previous = node->previous;
        node->previous = 0;
    }
}

static __inline__ void Insert(Node *node, Vec4 *low, Vec4 *high, int tree, unsigned int flags)
{
    Unlink(node);
    node->tree = tree;
    func_0973F8(&D_00244FF8[tree], node, low, high, flags);
}

static __inline__ void UpdateNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_083F28(&low, &high, node->owner))
        Insert(node, &low, &high, IsLarge(&low, &high), flags);
    else
        Unlink(node);
}

int func_1671F8(Object *object, State *state)
{
    Config *config = state->config;
    Vec4 delta;
    float squared;

    state->holding = 1;
    state->field_112 = 0;
    Subtract(&delta, &config->target->position, &object->position);
    squared = Dot(&delta, &delta);
    if (squared >= 0.5f) {
        float distance;
        float share;

        Spring(&state->speed, (0.33333334f * STEP), &state->speed_velocity, D_002209C8.stiffness, D_002209C8.damping, D_002209C8.limit);
        distance = sqrtf(squared);
        share = distance / state->distance;
        SmoothVector(&object->forward, &config->target->forward, &state->start_forward, share);
        Normalize(&object->forward);
        Cross(&object->right, &D_0022CB88, &object->forward);
        Normalize(&object->right);
        Cross(&object->up, &object->forward, &object->right);
        Scale(&delta, state->speed / distance);
        Add(&object->position, &delta);
        UpdateNode(&state->node, NodeFlags(object) | 0x1010);
    }
    if (object->step == 1) {
        object->step = 2;
        object->timer = 0.0f;
    } else if (object->step == 2) {
        func_1671C0(object, 0);
        object->step = 3;
        object->timer = 0.0f;
    } else if (object->step == 3) {
        if (state->held != 0)
            func_1683E8(object, state, state->held);
        func_166E38(object);
        object->timer += (1.0f / 25.0f);
        if (object->timer >= 0.75f) {
            object->step = 4;
            object->timer = 0.0f;
        }
    } else if (object->step == 4) {
        if (state->held != 0)
            func_16AEE8(object, state, state->held);
        else
            config->prop->flags &= ~0x10;
        if (state->pending != 0) {
            func_166550(object);
            return 1;
        }
        state->held = 0;
        object->step = 5;
        object->timer = 0.0f;
    }
    if (object->step == 5) {
        if (state->pending != 0) {
            func_166550(object);
            return 1;
        }
        state->holding = 1;
        if (state->held == 0) {
            if (func_168310(object, &state->held) && func_1684E0(object, state))
                func_168528(object, state, state->grab_point, state->held);
        } else {
            func_1683E8(object, state, state->held);
            object->timer += (1.0f / 25.0f);
            if (object->timer >= 0.75f) {
                func_1671C0(object, 0);
                object->step = 6;
                object->timer = 0.0f;
            }
        }
    } else if (object->step == 6) {
        if (state->pending != 0) {
            func_166550(object);
            return 1;
        }
        state->holding = 1;
        func_166E38(object);
        object->timer += (1.0f / 25.0f);
        if (object->timer >= 0.75f) {
            func_16AEE8(object, state, state->held);
            state->held = 0;
            object->step = 5;
            object->timer = 0.0f;
        }
    }
    return 0;
}
