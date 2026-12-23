/* RAC5 role
 * Symbol: func_1E51C8
 * Name: ApplyImpulse
 * Kind: descriptive
 * Subsystem: Object movement / Planar velocity
 * Confidence: medium
 * Behavior: Adds a planar impulse to a moving object. When the impulse comes
 *   from an object with the class key 0x85CFFFDC, it first stops the current
 *   sound of the object and clears a timer. The part of the impulse along the
 *   axis of the object is added to its forward speed; the rest is added to its
 *   sideways velocity, which is split again into a direction and a length.
 * Evidence: 0x85CFFFDC is the key of the class ObstacleBouncer in the class
 *   callbacks. func_083F98 stops a positional sound. The function is stored in
 *   a callback record that a loader of the same module fills; the owner of
 *   that record is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1E51C8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1E51C8 */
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
    char pad00[0x24];
    unsigned int class_id;
} Model;

typedef struct {
    float speed;
    char pad04[8];
    float drift_length;
    Vec2 drift;
    char pad18[0x40];
    char *sound;
    char pad5C[0x2C];
    unsigned short sound_timer;
} State;

typedef struct {
    char pad00[0x20];
    Vec3 axis;
    char pad2C[0x14];
    Model *model;
    char pad44[0x14];
    State *state;
} Object;

extern float sqrtf(float x);
extern void func_083F98(char *record);

static __inline__ float DotPlanar(const Vec3 *axis, const Vec2 *v)
{
    return axis->x * v->x + axis->z * v->y;
}

static __inline__ void AddScaledPlanar(Vec2 *out, const Vec2 *v, const Vec3 *axis, float scale)
{
    out->x = v->x + axis->x * scale;
    out->y = v->y + axis->z * scale;
}

static __inline__ void AddScaled(Vec2 *out, const Vec2 *a, const Vec2 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
}

static __inline__ float SetLength(Vec2 *v, float length)
{
    float square = v->x * v->x + v->y * v->y;
    float len;

    if (square < 2.3841858e-7f)
        return 0.0f;
    len = sqrtf(square);
    square = length / len;
    v->x = square * v->x;
    v->y = square * v->y;
    return len;
}

static __inline__ void AddDrift(Vec2 *direction, float *length, const Vec2 *v)
{
    AddScaled(direction, v, direction, *length);
    *length = SetLength(direction, 1.0f);
}

void func_1E51C8(Object *object, Object *other, const Vec2 *impulse)
{
    State *state = object->state;
    float forward;
    Vec2 side;

    if (other != 0 && other->model->class_id == 0x85CFFFDCU) {
        if (state->sound != 0)
            func_083F98(state->sound);
        state->sound_timer = 0;
    }
    forward = DotPlanar(&object->axis, impulse);
    state->speed += forward;
    AddScaledPlanar(&side, impulse, &object->axis, -forward);
    AddDrift(&state->drift, &state->drift_length, &side);
}
