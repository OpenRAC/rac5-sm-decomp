/* RAC5 role
 * Symbol: func_11BC08
 * Name: UpdateBoostCone
 * Kind: inferred
 * Subsystem: Skyboard race / Track objects
 * Confidence: medium
 * Behavior: Updates a cone shaped push zone of the race track. For each of
 *   the four racers it finds the nearest point on the axis of the cone and
 *   skips racers outside the radius there. The others are pushed along the
 *   axis, with a strength that falls off near the end and near the rim, and
 *   the direction can be reversed. For the local racer the push is replaced by
 *   a change of the racer velocity, weaker when the view turned against the
 *   push. At the end it stores the distance to the camera and changes to state
 *   3 when its time is over.
 * Evidence: func_1311E0 returns one of four racers of the race record
 *   D_001668A4 and func_1311A0 the local index. func_0FAA60 is a placement of
 *   the nearest point on segment function, and func_057270 adds a vector to
 *   the direction and speed of the local racer at D_00186D40. func_11B0C8 is
 *   the state change of the same object. What the object looks like in the
 *   game is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x11BC08; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x11BC08 */
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct { u8 value; } Flag;
typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    float push;
    float boost;
    float end_radius;
    float length;
    char pad10[0x1D - 0x10];
    u8 reversed;
} Config;

typedef struct {
    char pad00[0x60];
    float camera_distance;
    float start_radius;
    char pad68[4];
    Vec3 axis;
    u8 dirty;
} State;

typedef struct {
    Matrix matrix;
    char pad40[5];
    u8 phase;
    char pad46[0x54 - 0x46];
    Config *config;
    State *state;
    char pad5C[0x70 - 0x5C];
    float time;
} Object;

extern Object *D_001668A4;
extern Matrix D_00186D40;
extern Vec3 D_00175308;
extern Vec3 D_001752D8;

extern float sqrtf(float);
extern float fabsf(float);
extern int func_1311A0(Object *);
extern Object *func_1311E0(Object *, u8);
extern float func_0FAA60(Vec3 *, const Vec4 *, const Vec3 *, const Vec3 *);
extern int func_057DD8(void);
extern void func_057228(Vec3 *, int);
extern float func_053260(void);
extern void func_0FD3B8(Vec3 *, const Vec4 *, const Vec3 *, float);
extern void func_057270(Vec3 *);
extern void func_11B448(Object *);
extern void func_11B040(Object *);
extern void func_11B0C8(Object *, u8, u8);

static inline Matrix *GetCamera(void)
{
    return &D_00186D40;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline float Length(const Vec3 *v)
{
    return Sqrt(LengthSquared(v));
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Copy(Vec3 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Copy3(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Negate(Vec3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static inline void Scaled(Vec3 *out, const Vec3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static inline void Add(Vec3 *v, const Vec4 *b)
{
    v->x += b->x;
    v->y += b->y;
    v->z += b->z;
}

static inline void Move(Vec4 *v, const Vec3 *b)
{
    v->x += b->x;
    v->y += b->y;
    v->z += b->z;
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Subtract(Vec3 *v, const Vec4 *b)
{
    v->x -= b->x;
    v->y -= b->y;
    v->z -= b->z;
}

static inline float Distance(const Vec4 *a, const Vec4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return Sqrt(x * x + y * y + z * z);
}

static inline void SetLength(Vec3 *out, const Vec3 *v, float length)
{
    float scale;

    scale = length / Length(v);
    Scaled(out, v, scale);
}

static inline void SetLengthSafe(Vec3 *out, const Vec3 *v, float length)
{
    float d = LengthSquared(v);
    float scale;

    if (d < 2.3841858e-07f)
        return;
    d = Sqrt(d);
    scale = length / d;
    Scaled(out, v, scale);
}

static inline void Normalize(Vec3 *v, float full)
{
    float d = LengthSquared(v);
    float scale;

    if (d < 2.3841858e-07f)
        return;
    d = Sqrt(d);
    scale = full / d;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static inline float Clamp(float x)
{
    x += fabsf(x);
    return (x + 2.0f - fabsf(2.0f - x)) * 0.25f;
}

static inline u8 IsZero(float x)
{
    Flag zero;

    zero.value = fabsf(x) <= 1e-5f;
    return zero.value;
}

static inline u8 IsEqual(const Vec3 *a, const Vec3 *b)
{
    Flag equal;

    equal.value = IsZero(a->x - b->x) && IsZero(a->y - b->y) && IsZero(a->z - b->z);
    return equal.value;
}

void func_11BC08(Object *object)
{
    Config *config = object->config;
    State *state = object->state;
    Vec3 end;
    Matrix *camera = &D_00186D40;
    int local;
    float full;
    int i;

    if (!D_001668A4)
        return;
    SetLength(&end, &state->axis, config->length);
    Add(&end, &object->matrix.position);
    local = func_1311A0(D_001668A4);
    full = 1.0f;
    for (i = 0; i < 4; i++) {
        Vec3 closest;
        Vec3 delta;
        Vec3 push;
        Vec3 center;
        Object *racer = func_1311E0(D_001668A4, i);
        float t;
        float radius;
        float distance;
        float strength;

        if (racer == 0)
            continue;
        Copy(&center, &racer->matrix.position);
        center.y += 0.75f;
        t = func_0FAA60(&closest, &object->matrix.position, &end, &center);
        if (t <= 0.0f || t > 1.0f)
            continue;
        radius = Lerp(state->start_radius, config->end_radius, t) + 0.75f;
        Sub(&delta, &center, &closest);
        distance = LengthSquared(&delta);
        if (distance > radius * radius)
            continue;
        strength = Clamp((1.0f - t) / (1.0f - 0.8f));
        distance = Sqrt(distance);
        strength *= Clamp((radius - distance) / (radius * (1.0f - 0.6f)));
        SetLength(&push, &state->axis, config->push * 0.4f * strength);
        if (config->reversed)
            Negate(&push);
        if (i == local && func_057DD8()) {
            Vec3 view;
            Vec3 wind;

            func_057228(&push, 5);
            func_0FD3B8(&view, &GetCamera()->forward, &D_00175308, func_053260());
            Subtract(&view, &GetCamera()->forward);
            if (!IsEqual(&view, &D_001752D8)) {
                float along;

                Copy3(&wind, &state->axis);
                if (config->reversed)
                    Negate(&wind);
                Normalize(&view, full);
                along = Dot(&view, &wind);
                if (along < 0.0f)
                    strength *= Lerp(0.35f, full, along + full);
            }
            SetLengthSafe(&push, &state->axis, config->boost * 0.3f * strength);
            if (config->reversed)
                Negate(&push);
            func_057270(&push);
        } else {
            Move(&racer->matrix.position, &push);
        }
    }
    state->camera_distance = Distance(&camera->position, &object->matrix.position);
    if (state->dirty) {
        func_11B448(object);
        state->dirty = 0;
    }
    func_11B040(object);
    if (object->time <= 0.0f)
        func_11B0C8(object, object->phase, 3);
}
