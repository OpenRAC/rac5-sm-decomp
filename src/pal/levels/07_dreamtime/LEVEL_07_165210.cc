/* RAC5 role
 * Symbol: func_165210
 * Name: DropshipC_Update
 * Kind: descriptive
 * Subsystem: Dreamtime / Dropship
 * Confidence: high
 * Behavior: Per-frame update of the dropship. It clears the holding flag and
 *   then acts on the current mode: take a given point as its goal, follow a
 *   closed path (forever or until its end) while it turns to the leading point
 *   and refreshes its node in the collision tree, run one of four order
 *   functions, start a sound together with one of them, or fly straight toward
 *   the target of the order until it is close enough and then ask for the next
 *   order.
 * Evidence: The class callback table names it DropshipC::update. func_015568
 *   is the accepted path follower, func_0166E0 the accepted spring turn and
 *   func_0973F8 inserts the node into one of two collision trees. func_1671F8
 *   and func_167B10 are two of the order functions. What func_168588 and
 *   func_169D40 do in detail is not established here.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x166540
 */

/* LEVEL_07.REL:0x166540 */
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
    int field_00;
    void *path;
    Object *target;
} Config;

typedef struct Voice Voice;

typedef struct {
    Node node;
    char pad018[0x88];
    Vec3 point;
    Vec3 turn_speed;
    char pad0B8[4];
    float bank;
    float bank_speed;
    Config *config;
    char pad0C8[0x18];
    Voice *voice;
    char pad0E4[0x2C];
    unsigned char holding;
    unsigned char path_index;
    signed char field_112;
} State;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec3 position;
    float position_w;
    Class *type;
    unsigned char part;
    unsigned char mode;
    char pad46[0x12];
    State *state;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    char data[0x68];
} Tree;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSettings;

typedef struct {
    char pad00[0x14];
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
} Sound;

extern "C" {
extern Sound *D_0021B9D0;
extern SpringSettings D_002209C8;
extern Tree D_00244FF8[];

extern float sqrtf(float x);
extern Vec3 *func_01AA20(void);
extern int func_015568(Vec3 *position, Vec3 *point, void *path, unsigned char *index, int loop, float *progress, float step, float scale);
extern void func_0166E0(Object *object, Vec3 *direction, Vec3 *speed, float *bank, float *bank_speed, SpringSettings *settings, float scale);
extern int func_083F28(Vec4 *low, Vec4 *high, Object *object);
extern void func_0973F8(Tree *tree, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_082B38(Object *object, Sound *sound, Voice **handle, int loop, int c4, int b1, unsigned char prio, int b0, float f0, float f1, float f2, float f3);
extern void func_166550(Object *object);
extern int func_1671F8(Object *object, State *state);
extern int func_167B10(Object *object, State *state);
extern int func_168588(Object *object, State *state);
extern void func_169D40(Object *object, State *state);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void AddScaled(Vec3 *out, const Vec3 *in, float s)
{
    out->x += in->x * s;
    out->y += in->y * s;
    out->z += in->z * s;
}

static inline void Scale(Vec3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void Normalize(Vec3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;

    if (squared < 2.3841858e-07f)
        return;
    length = Sqrt(squared);
    Scale(v, 1.0f / length);
}

static inline float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static inline unsigned int NodeFlags(const Object *object)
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

static inline int IsLarge(const Vec4 *low, const Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void Unlink(Node *node)
{
    if (node->previous != 0) {
        node->previous->next = node->next;
        if (node->next != 0)
            node->next->previous = node->previous;
        node->previous = 0;
    }
}

static inline void Insert(Node *node, Vec4 *low, Vec4 *high, int tree, unsigned int flags)
{
    Unlink(node);
    node->tree = tree;
    func_0973F8(&D_00244FF8[tree], node, low, high, flags);
}

static inline void UpdateNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_083F28(&low, &high, node->owner))
        Insert(node, &low, &high, IsLarge(&low, &high), flags);
    else
        Unlink(node);
}

static inline int FollowPath(Object *object, State *state)
{
    return func_015568(&object->position, &state->point, state->config->path, &state->path_index, 1, 0, (0.33333334f * STEP), 2.0f);
}

static inline void TurnTo(Object *object, State *state, Vec3 *direction, float bank)
{
    func_0166E0(object, direction, &state->turn_speed, &state->bank, &state->bank_speed, &D_002209C8, bank);
}

static inline void PlaySound(Object *object, Sound *sound)
{
    State *state = object->state;

    if (sound != 0 && state->voice == 0)
        func_082B38(object, sound, &state->voice, 0, 0, 0, 0, 1, sound->field_14, sound->field_18, sound->field_1C, sound->field_20);
}

extern "C" void func_165210(Object *object)
{
    State *state = object->state;

    state->field_112 = -1;
    state->holding = 0;
    switch (object->mode) {
    case 1:
        state->holding = 1;
        Copy(&state->point, func_01AA20());
        break;
    case 2: {
        Vec3 delta;

        FollowPath(object, state);
        Subtract(&delta, &state->point, &object->position);
        Normalize(&delta);
        TurnTo(object, state, &delta, 1.0f);
        UpdateNode(&state->node, NodeFlags(object) | 0x1010);
        break;
    }
    case 3:
        func_1671F8(object, state);
        break;
    case 5: {
        Vec3 delta;

        if (FollowPath(object, state)) {
            func_166550(object);
            break;
        }
        Subtract(&delta, &state->point, &object->position);
        Normalize(&delta);
        TurnTo(object, state, &delta, 1.0f);
        UpdateNode(&state->node, NodeFlags(object) | 0x1010);
        break;
    }
    case 6:
        func_167B10(object, state);
        break;
    case 7:
        func_168588(object, state);
        break;
    case 8:
        PlaySound(object, D_0021B9D0);
        func_169D40(object, state);
        break;
    case 9: {
        Vec3 delta;
        const Vec3 *target = &state->config->target->position;

        Subtract(&delta, target, &object->position);
        Normalize(&delta);
        AddScaled(&object->position, &delta, (0.33333334f * STEP));
        if (DistanceSquared(target, &object->position) <= 2.0f)
            func_166550(object);
        else
            TurnTo(object, state, &delta, 0.1f);
        break;
    }
    }
}
