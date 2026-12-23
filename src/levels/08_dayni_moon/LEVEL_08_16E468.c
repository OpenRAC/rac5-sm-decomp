/* RAC5 role
 * Symbol: func_16E468
 * Name: ApplyPush
 * Kind: descriptive
 * Subsystem: Object movement / Planar velocity
 * Confidence: medium
 * Behavior: Applies a planar push to an object. When the last argument is
 *   set, the object is in its third phase, its shape is high enough and it is
 *   in state 0, it first passes the contact on with a force of 2. Then the
 *   part of the push along the object axis is added to an offset, the rest is
 *   added to the planar velocity, and the velocity is split again into
 *   direction and speed. Returns nothing.
 * Evidence: The second half repeats the accepted LEVEL_04:166208.
 *   func_20D6E8 gets the object, the owner of its settings, the other object
 *   and the contact point. The meaning of the phase and of the height
 *   D_00279148 is not established, and the body is reached only through a
 *   pointer or an open caller.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x16E468; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x16E468 */
typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float offset;
    char pad_04[8];
    float speed;
    Vec2 velocity;
    char pad_18[0x26];
    unsigned char phase;
} State;

typedef struct {
    char pad_00[8];
    float height;
} Shape;

typedef struct Object Object;

typedef struct {
    Object *owner;
} Settings;

struct Object {
    char pad_00[0x20];
    Vec3 normal;
    char pad_2C[0x19];
    unsigned char state;
    char pad_46[2];
    Shape *shape;
    char pad_4C[8];
    Settings *settings;
    State *work;
};

extern float D_00279148;

extern void func_20D6E8(Object *object, Object *owner, Object *other, const Vec2 *point, float force);
extern float sqrtf(float x);

static __inline__ float Dot(const Vec3 *a, const Vec2 *b)
{
    return a->x * b->x + a->z * b->y;
}

static __inline__ void AddScaled(Vec2 *out, const Vec2 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->z * scale;
}

static __inline__ void AddScaled2(Vec2 *out, const Vec2 *a, const Vec2 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
}

static __inline__ void Scale(Vec2 *out, const Vec2 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Normalize(Vec2 *v, float *out)
{
    float one = 1.0f;
    float value = v->x * v->x + v->y * v->y;
    float length;
    float result;

    if (value < 2.384185791015625e-07f) {
        result = 0.0f;
    } else {
        length = Sqrt(value);
        value = one / length;
        Scale(v, v, value);
        result = length;
    }
    *out = result;
}

static __inline__ int IsLoose(const Object *object, const State *state)
{
    return state->phase == 3 && object->shape->height >= D_00279148;
}

void func_16E468(Object *object, Object *other, Vec2 *direction, const Vec2 *point, int repeat)
{
    Settings *settings = object->settings;
    State *state = object->work;
    Vec2 push;
    float along;

    if (repeat) {
        unsigned char loose = IsLoose(object, state);

        if (loose && object->state == 0)
            func_20D6E8(object, settings->owner, other, point, 2.0f);
    }
    along = Dot(&object->normal, direction);
    state->offset += along;
    AddScaled(&push, direction, &object->normal, -along);
    AddScaled2(&state->velocity, &push, &state->velocity, state->speed);
    Normalize(&state->velocity, &state->speed);
}
