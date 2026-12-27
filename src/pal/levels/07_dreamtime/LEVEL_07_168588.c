/* RAC5 role
 * Symbol: func_168588
 * Name: UpdateBeamAttack
 * Kind: descriptive
 * Subsystem: Dreamtime / Enemy behaviour
 * Confidence: medium
 * Behavior: State callback of the DropshipC object for one kind of order. By
 *   the step byte at 0x46 it flies to the target of the order while turning
 *   with a damped spring, moves smoothly to a second place, waits there until
 *   func_01AB50 reports the zone of the order, and then repeats a cycle:
 *   follow the player's x position, aim a beam 26 units high, sweep the beam
 *   forward by 5 units and pause. Two last steps play an effect at the cargo
 *   object or raise a model from 15 to 25.375 and end the state through
 *   func_07E7F0 with result 1; otherwise it returns 0. Its node in the
 *   collision tree is refreshed every frame.
 * Evidence: The caller LEVEL_07:0x165210 is documented as DropshipC::update
 *   and runs this function in its state 7 with the same object and state
 *   records as the exact neighbour LEVEL_07:0x1671F8. func_1671C0,
 *   func_169A58, func_16B5D8 and func_16CCA0 create, end, move and apply the
 *   beam kept at 0xDC, and func_169A90 moves the object between two sides of
 *   its target. The meaning of the last two steps is not confirmed.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1698B8
 */

/* LEVEL_07.REL:0x1698B8 */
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
    char pad00[0x28];
    void (*sync)(Object *object);
} Methods;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[8];
    Methods *methods;
    char pad14[0x2B];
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

typedef struct Beam Beam;

typedef struct {
    void *zone;
    char pad04[4];
    Object *target;
    char pad0C[4];
    Object *place;
} Config;

typedef struct {
    Node node;
    char pad018[0x88];
    Vec3 aim;
    Vec3 start;
    float share;
    float speed;
    float speed_velocity;
    Config *config;
    char pad0C8[0x14];
    Beam *beam;
    char pad0E0[0x2C];
    float amount;
    unsigned char holding;
    unsigned char side;
    unsigned char field_112;
} State;

typedef struct {
    char pad00[8];
    Object *model;
    char pad0C[0x18];
    Object *cargo;
} Settings;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Class *type;
    unsigned char part;
    unsigned char mode;
    unsigned char step;
    char pad47[0xD];
    Settings *settings;
    State *state;
    char pad5C[8];
    int flags;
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

typedef struct {
    char pad00[8];
} Effect;

typedef struct {
    float delay;
} Timing;

extern float D_0020359C;
extern SpringSettings D_002209C8;
extern int D_0021B9D8;
extern float D_0021B9DC;
extern unsigned char D_0021BA11;
extern const Vec4 D_0022CB88;
extern Effect D_00234BB0;
extern float D_00234BB8;
extern Tree D_00244FF8[];
extern Timing D_0024AA70;
extern float D_0024B424;

extern float sqrtf(float x);
extern Vec3 *func_01AA20(void);
extern int func_01AB50(void *zone);
extern int func_028218(int context, int handle);
extern void func_077B00(Effect *effect, Object *object, int mode, const Vec4 *direction, const Vec3 *position);
extern void func_07E7F0(Object *object, int notify);
extern int func_083F28(Vec4 *low, Vec4 *high, Object *object);
extern void func_0973F8(Tree *tree, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_0B4298(int owner, unsigned char flag, float value, float amount);
extern void func_166AA0(Object *object);
extern void func_166E38(Object *object);
extern void func_1671C0(Object *object, int kind);
extern void func_1698E8(Object *object, State *state);
extern void func_169A58(Object *object, State *state);
extern void func_169A90(Object *object, State *state);
extern void func_16B5D8(Object *object);
extern void func_16CCA0(Beam *beam);

static inline int *MinInt(int *a, int *b)
{
    return *a < *b ? a : b;
}

static inline void Spring(float *value, float target, float *velocity, float stiffness, float damping, float limit)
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

static inline void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Copy(Vec3 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void SetHeight(Vec3 *out, float y)
{
    out->y = y;
}

static inline void AddScaled(Vec4 *out, const Vec4 *in, float s)
{
    out->x += in->x * s;
    out->y += in->y * s;
    out->z += in->z * s;
}

static inline void Scale(Vec4 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline float Normalize(Vec4 *v)
{
    float squared = Dot(v, v);
    float length;

    if (squared < 2.3841858e-07f)
        return 0.0f;
    length = sqrtf(squared);
    Scale(v, 1.0f / length);
    return length;
}

static inline void SpringVector(Vec4 *value, const Vec4 *target, Vec3 *velocity, const SpringSettings *settings)
{
    Spring(&value->x, target->x, &velocity->x, settings->stiffness, settings->damping, settings->limit);
    Spring(&value->y, target->y, &velocity->y, settings->stiffness, settings->damping, settings->limit);
    Spring(&value->z, target->z, &velocity->z, settings->stiffness, settings->damping, settings->limit);
}

static inline float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static inline void Sync(Object *object)
{
    if (object->type->methods->sync)
        object->type->methods->sync(object);
}

static inline float Smooth(const float *a, const float *b, float t)
{
    if (t <= 0.0001f)
        return *a;
    if (t >= 0.999f)
        return *b;
    return (*b - *a) * (t * t * -2.0f * t + t * t * 3.0f) + *a;
}

static inline void SmoothVector(Vec4 *out, const Vec4 *a, const Vec4 *b, float t)
{
    out->x = Smooth(&a->x, &b->x, t);
    out->y = Smooth(&a->y, &b->y, t);
    out->z = Smooth(&a->z, &b->z, t);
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
    if (((unsigned int)object->flags >> 3) & 1)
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

int func_168588(Object *object, State *state)
{
    Settings *settings = object->settings;
    Config *config = state->config;
    Vec4 delta;

    state->field_112 = 0;
    if (object->step >= 7) {
        func_0B4298(0x169B, 75, D_0021B9DC, state->amount);
        D_0024B424 = 2.0f;
    }
    if (object->step == 0) {
        float distance;

        Subtract(&delta, &config->target->position, &object->position);
        distance = Normalize(&delta);
        SpringVector(&object->forward, &delta, &state->start, &D_002209C8);
        Normalize(&object->forward);
        Cross(&object->right, &D_0022CB88, &object->forward);
        Cross(&object->up, &object->forward, &object->right);
        if (distance >= 0.5f) {
            Spring(&state->speed, (0.33333334f * STEP), &state->speed_velocity, D_002209C8.stiffness, D_002209C8.damping, D_002209C8.limit);
            if (state->speed > distance)
                state->speed = distance;
            AddScaled(&object->position, &object->forward, state->speed);
        } else {
            Copy(&state->start, &object->forward);
            object->step = 2;
            object->timer = 0.0f;
        }
    } else if (object->step == 2) {
        Copy(&state->start, &object->forward);
        object->step = 1;
        object->timer = 0.0f;
    } else if (object->step == 1) {
        if (object->timer < 1.0f) {
            object->timer += (0.016666668f);
            if (object->timer > 1.0f)
                object->timer = 1.0f;
            SmoothVector(&object->forward, (Vec4 *)&state->start, &config->place->forward, object->timer);
            Normalize(&object->forward);
            Cross(&object->right, &D_0022CB88, &object->forward);
            Normalize(&object->right);
            Cross(&object->up, &object->forward, &object->right);
            SmoothVector(&object->position, &config->target->position, &config->place->position, object->timer);
        } else if (func_01AB50(config->zone)) {
            object->step = 7;
            state->side = 0;
            state->share = 0.0f;
            state->speed_velocity = 0.0f;
            object->timer = D_0024AA70.delay + 5.0f;
            Copy(&state->start, &object->position);
            func_1698E8(object, state);
            func_1671C0(object, 1);
        }
    } else if (object->step == 7) {
        Spring(&object->timer, func_01AA20()->x - 1.0f, &state->speed_velocity, 0.02f, 0.2f, 1000.0f);
        state->holding = 1;
        func_1698E8(object, state);
        func_166E38(object);
        func_16CCA0(state->beam);
        func_16B5D8(object);
        func_169A90(object, state);
    } else if (object->step == 8) {
        float limit;

        func_169A90(object, state);
        limit = 1.0f;
        if (D_0021B9D8 >= 6)
            limit = 2.0f;
        else if (D_0021B9D8 >= 3)
            limit = 1.5f;
        object->timer += (1.0f / 25.0f);
        if (object->timer >= limit) {
            Vec3 *player;

            object->timer = 0.0f;
            object->step = 9;
            player = func_01AA20();
            state->aim.x = player->x;
            state->aim.z = player->z - 2.5f;
            SetHeight(&state->aim, 26.0f);
            state->aim.x -= 1.0f;
            return 0;
        }
    } else if (object->step == 9) {
        func_169A90(object, state);
        func_166AA0(object);
        object->timer += (1.0f / 25.0f);
        if (object->timer >= 0.25f) {
            func_1671C0(object, 1);
            object->timer = 0.0f;
            object->step = 10;
            return 0;
        }
    } else if (object->step == 10) {
        func_169A90(object, state);
        object->timer += (1.0f / 25.0f);
        if (object->timer >= 0.75f) {
            state->speed = state->aim.z;
            object->step = 11;
            object->timer = 0.0f;
            return 0;
        }
        state->holding = 1;
        func_166E38(object);
        func_16CCA0(state->beam);
    } else if (object->step == 11) {
        func_169A90(object, state);
        object->timer += (0.10000001f * STEP);
        if (object->timer > 1.0f) {
            func_169A58(object, state);
            object->step = 8;
            object->timer = 0.0f;
            return 0;
        }
        state->aim.z = Lerp(state->speed, state->speed + 5.0f, object->timer);
        func_16B5D8(object);
        state->holding = 1;
        func_166E38(object);
        func_16CCA0(state->beam);
    } else if (object->step == 3) {
        object->timer = 0.0f;
        object->step = 6;
        if (func_028218(7, 0x5743451E) == 1) {
            Object *cargo = settings->cargo;

            Copy((Vec3 *)&delta, &cargo->position);
            delta.y += 5.0f;
            func_077B00(&D_00234BB0, cargo, 1, &D_0022CB88, (Vec3 *)&delta);
        }
    } else if (object->step == 6) {
        if (func_028218(7, 0x5743451E) == 1) {
            object->timer += (1.0f / 25.0f);
            if (object->timer > D_00234BB8) {
                Object *cargo = settings->cargo;

                cargo->flags &= ~0x20;
                cargo->flags &= ~0x10;
                D_0021BA11 = 1;
                func_07E7F0(object, 1);
                return 1;
            }
        } else {
            Object *model = config->place->settings->model;
            float bottom = 15.0f;
            float top = 25.375f;

            object->timer += (1.0f / 50.0f);
            if (object->timer > 1.0f)
                object->timer = 1.0f;
            model->position.y = Smooth(&bottom, &top, object->timer);
            Sync(model);
            if (object->timer >= 1.0f) {
                D_0021BA11 = 1;
                func_07E7F0(object, 1);
                return 1;
            }
        }
    }
    UpdateNode(&state->node, NodeFlags(object) | 0x1010);
    return 0;
}
