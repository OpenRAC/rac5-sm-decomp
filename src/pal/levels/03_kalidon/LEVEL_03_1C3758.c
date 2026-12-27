/* RAC5 role
 * Symbol: func_1C3758
 * Name: Rider_UpdateMovement
 * Kind: descriptive
 * Subsystem: Actors / Riders
 * Confidence: medium
 * Behavior: Runs one frame of the movement of a rider. It turns the rider
 *   towards its wanted direction with damped springs and leans it into the
 *   turn, picks the speed for the current path point or mode, pushes the
 *   velocity forward, brakes the sideways part and limits the length. It then
 *   moves the position in short steps, pushing it out of the ground after each
 *   step, keeps it away from the object at D_0024FFC0 and files the rider
 *   again in the grid by its size.
 * Evidence: Its only two callers run it every frame, after the update that
 *   sets the wanted direction and the drive value that this function reads.
 *   func_022BB0 returns the push out of a sphere of the given radius,
 *   func_1C3508 keeps the position three units away from D_0024FFC0, and
 *   func_081B70 and func_0951A0 compute the bounds and file the node. The word
 *   rider comes from the earlier sources of the same record; the class name is
 *   not known.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x1C4CB8
 */

/* LEVEL_03.REL:0x1C4CB8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Sound Sound;
typedef struct Slot {
    char pad_00[0x68];
} Slot;

typedef struct Node {
    struct Node *next;
    char pad_04[0xB];
    unsigned char kind;
    void *owner;
    struct Node **link;
} Node;

typedef struct {
    float stiffness;
    float damping;
    float most;
} SpringSet;

typedef struct {
    Vec3 position;
    float *speed;
} PathPoint;

typedef struct {
    char pad_00[4];
    PathPoint *points;
    char pad_08[0xC];
    unsigned short count;
    unsigned char timed;
} Path;

typedef struct {
    Path *path;
    char pad_04[8];
    float speed;
} Config;

typedef struct {
    Vec3 velocity;
    Vec3 direction;
    Vec3 turn;
    float base;
    float extra;
    float limit;
    float drive;
    char pad_34[8];
    float forced;
    float lean;
    float lean_change;
    char pad_48[0x20];
    int point;
    char pad_6C[8];
    unsigned char boost;
    char pad_75[0x17];
    Vec3 axis;
    char pad_98[0xC];
    float height;
    char pad_A8[0x24];
    float radius;
    char pad_D0[0x18];
    Node node;
    unsigned int flags;
    unsigned char side;
    unsigned char mode;
} RiderState;

typedef struct {
    Vec4 forward;
    Vec4 up;
    Vec4 side;
    Vec4 pos;
    char pad_40[0x14];
    Config *config;
    RiderState *state;
} Rider;

extern float D_0020791C;
extern SpringSet D_00221D00;
extern Vec3 D_00230D58;
extern Vec3 D_00230D88;
extern Slot D_0024A578[];
extern Rider D_0024FFC0;
extern float D_003B3438;
extern float D_003B343C;
extern Sound *D_003B3440[7];

extern float sqrtf(float x);
extern float fabsf(float x);
extern int func_022BB0(Vec3 *out, Vec3 *position, int mask, int a, int b, float radius);
extern int func_081B70(Vec4 *low, Vec4 *high, void *owner);
extern void func_0951A0(Slot *slot, Node *node, const Vec4 *low, const Vec4 *high, unsigned int flags);
extern void func_122548(Vec3 *out, const Vec3 *vector, const Vec3 *axis, float angle);
extern void func_126EE0(Rider *out, Rider *in, int flag, float x, float y, float z);
extern void func_1C3508(Rider *rider);
extern void func_1C5518(Rider *rider, Sound *sound);
extern unsigned int func_203908(float value) __attribute__((const));

static inline Vec3 *AsVec3(Vec4 *v)
{
    return (Vec3 *)v;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Copy4(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static inline void Add(Vec3 *out, const Vec3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(Vec3 *out, float scale, const Vec3 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static inline void AddScaled(Vec3 *out, const Vec3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static inline void SubtractScaled(Vec3 *out, const Vec3 *v, float scale)
{
    out->x -= v->x * scale;
    out->y -= v->y * scale;
    out->z -= v->z * scale;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline void Normalize(Vec3 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;
    float inverse;

    if (length < 2.3841858e-07f)
        return;
    inverse = 1.0f / sqrtf(length);
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

static inline void Project(Vec3 *out, const Vec3 *axis, const Vec3 *v)
{
    Scale(out, Dot(axis, v) / Dot(axis, axis), axis);
}

static inline const int *MinInt(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline const unsigned int *MinCount(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static inline const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static inline const float *ClampRef(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : *value > *high ? high : value;
}

static inline float Clamp(float value, float low, float high)
{
    value = *ClampRef(&value, &low, &high);
    return value;
}

static inline void Spring(float *value, float *change, float target, float stiffness, float damping, float most, int steps)
{
    int i;
    float next;

    for (i = 0; i < steps; i++) {
        next = (target - *value) * stiffness - *change * damping;
        *change = next;
        if (next > most) {
            *change = most;
        } else if (next < -most) {
            *change = -most;
        }
        *value += *change;
    }
}

static inline void SpringAxis(float *value, float *change, float target, const SpringSet *set)
{
    int steps = (int)(D_0020791C * 59.998802f);
    int limit = 2;

    Spring(value, change, target, set->stiffness, set->damping, set->most, *MinInt(&steps, &limit));
}

static inline void SpringVector(Vec3 *value, Vec3 *change, const Vec3 *target, const SpringSet *set)
{
    SpringAxis(&value->x, &change->x, target->x, set);
    SpringAxis(&value->y, &change->y, target->y, set);
    SpringAxis(&value->z, &change->z, target->z, set);
}

static inline void SpringAngle(float *angle, float *change, float target, float stiffness, float damping, float most)
{
    unsigned int steps = func_203908(D_0020791C * 59.998802f);
    unsigned int limit = 2;
    unsigned int count = *MinCount(&steps, &limit);
    unsigned int i;
    float next;

    for (i = 0; i < count; i++) {
        next = target - *angle;
        if (next > 3.1415927f)
            next -= 6.2831855f;
        else if (next < -3.1415927f)
            next += 6.2831855f;
        next = next * stiffness - *change * damping;
        *change = next;
        if (next > most)
            *change = most;
        else if (next < -most)
            *change = -most;
        *angle += *change;
        if (*angle > 3.1415927f)
            *angle -= 6.2831855f;
        else if (*angle < -3.1415927f)
            *angle += 6.2831855f;
    }
}

static inline float Blend(float from, float to, float part)
{
    return part * (to - from) + from;
}

static inline void Unlink(Node *node)
{
    if (node->link) {
        *node->link = node->next;
        if (node->next)
            node->next->link = node->link;
        node->link = 0;
    }
}

static inline int KindOf(const Vec4 *low, const Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void Move(Node *node, const Vec4 *low, const Vec4 *high, int kind, unsigned int flags)
{
    Unlink(node);
    node->kind = kind;
    func_0951A0(&D_0024A578[kind], node, low, high, flags);
}

static inline void Refile(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_081B70(&low, &high, node->owner)) {
        Move(node, &low, &high, KindOf(&low, &high), flags);
    } else {
        Unlink(node);
    }
}

void func_1C3758(Rider *rider)
{
    Config *config = rider->config;
    Path *path = config->path;
    RiderState *state = rider->state;
    Vec4 saved;
    Vec3 drag;
    Vec3 work;
    Vec3 push;
    Vec3 point;
    Vec3 hit;
    float scale;
    float length;
    float total;
    float step;
    float left;
    float slow;

    if (path == 0)
        return;
    if (state->mode < 2)
        func_1C5518(rider, D_003B3440[1]);
    else if (state->mode == 2)
        func_1C5518(rider, D_003B3440[2]);
    SpringVector(AsVec3(&rider->forward), &state->turn, &state->direction, &D_00221D00);
    Normalize(AsVec3(&rider->forward));
    Cross(AsVec3(&rider->side), AsVec3(&rider->forward), &D_00230D88);
    Normalize(AsVec3(&rider->side));
    Cross(AsVec3(&rider->up), AsVec3(&rider->side), AsVec3(&rider->forward));
    SpringAngle(&state->lean, &state->lean_change,
                Clamp(Dot(&state->turn, AsVec3(&rider->side)) * 0.6108653f / 0.01f, -0.6108653f, 0.6108653f), 0.04f, 0.2f, 10000.0f);
    func_122548(AsVec3(&rider->side), AsVec3(&rider->side), AsVec3(&rider->forward), state->lean);
    func_122548(AsVec3(&rider->up), AsVec3(&rider->up), AsVec3(&rider->forward), state->lean);
    Copy4(&saved, &rider->pos);
    func_126EE0(rider, rider, 0, 1.6f, 1.6f, 1.6f);
    Copy4(&rider->pos, &saved);
    if (path && state->point < path->count) {
        float *speed = path->points[state->point].speed;

        if (speed && path->timed && *speed != 0.0f)
            state->forced = *speed * (1.0f / 25);
    }
    if (state->forced > 0.0f)
        state->base = state->forced;
    else if (state->mode == 0)
        state->base = config->speed;
    else if (state->mode == 1 || state->mode == 2)
        state->base = config->speed + 0.12f;
    state->limit = state->base + state->extra;
    if (state->boost == 1)
        state->limit += 0.28f;
    else if (state->boost == 2)
        state->limit += -0.28f;
    {
        float low = (2.0f / 25);
        float high = STEP;

        state->limit = *ClampRef(&state->limit, &low, &high);
    }
    scale = state->limit / config->speed;
    AddScaled(&state->velocity, AsVec3(&rider->forward), state->drive * scale);
    if (fabsf(D_0024FFC0.pos.x - rider->pos.x) < 2.0f && fabsf(D_0024FFC0.pos.z - rider->pos.z) < 2.0f
        && D_0024FFC0.pos.y < rider->pos.y && rider->pos.y - D_0024FFC0.pos.y < 2.5f) {
        if (state->velocity.y < 0.0f)
            state->velocity.y = 0.0f;
    } else if (state->mode == 0 && state->height < 0.15f) {
        state->velocity.y += 0.01328f;
    } else {
        state->velocity.y -= 0.01328f;
    }
    Project(&drag, AsVec3(&rider->forward), &state->velocity);
    Subtract(&drag, &state->velocity, &drag);
    Scale(&drag, -(state->mode == 2 ? D_003B3438 : D_003B343C), &drag);
    Scale(&drag, scale, &drag);
    if (state->mode < 2) {
        Project(&work, &state->axis, &drag);
        Subtract(&drag, &drag, &work);
    }
    Add(&state->velocity, &drag);
    if (state->mode == 0) {
        Project(&work, &state->axis, &state->velocity);
        if (Dot(&work, &state->axis) < 0.0f)
            SubtractScaled(&state->velocity, &work, 0.1f);
    }
    Copy(&work, &state->velocity);
    if (state->mode < 2) {
        Project(&point, &state->axis, &work);
        Subtract(&work, &work, &point);
    }
    length = Length(&work);
    if (length > state->limit)
        Scale(&push, -(length - state->limit) / length, &work);
    else
        Copy(&push, &D_00230D58);
    Add(&state->velocity, &push);
    slow = (STEP - length) / (STEP - config->speed + 0.0001f);
    state->radius = Blend(1.1f, 1.0f, Clamp(slow, 0.0f, 1.0f));
    Copy(&point, AsVec3(&rider->pos));
    point.y += state->radius * 0.5f;
    total = Length(&state->velocity);
    step = state->radius * 0.33f;
    left = total;
    while (left > 0.0f) {
        float move = *Min(&step, &left);

        AddScaled(&point, &state->velocity, move / total);
        if (func_022BB0(&hit, &point, 0x78, 0, 0, state->radius))
            Add(&point, &hit);
        left -= move;
    }
    Copy(AsVec3(&rider->pos), &point);
    rider->pos.y -= state->radius * 0.5f;
    func_1C3508(rider);
    if (!(state->flags & 8))
        Refile(&state->node, state->flags);
}
