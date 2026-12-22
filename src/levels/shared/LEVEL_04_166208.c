/* RAC5 role
 * Symbol: func_166208
 * Name: SlideCallback
 * Kind: inferred
 * Subsystem: Level objects / Sliding motion
 * Confidence: medium
 * Behavior: Applies a planar push to an object. The part of the push along
 *   the object axis at 0x20 is added to an offset of its state, and the rest
 *   is added to the planar velocity, which is first scaled by the stored
 *   speed. It then normalizes the velocity and stores its length as the new
 *   speed, or 0 when it is almost zero. Returns nothing.
 * Evidence: The function is only reached through a pointer that
 *   LEVEL_04:166160 stores at offset 4 of the callback record
 *   LEVEL_04:0x3AE150. Only the x and z components of the axis are used with
 *   the two components of the push. The class of the object and the second
 *   parameter, which is not read, are not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x166208, LEVEL_08.REL + 0x16CF98; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_04.REL:0x166208 */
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
} State;

typedef struct {
    char pad_00[0x20];
    Vec3 normal;
    char pad_2C[0x58 - 0x2C];
    State *state;
} Object;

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

void func_166208(Object *object, int unused, Vec2 *direction)
{
    State *state = object->state;
    Vec2 push;
    float along = Dot(&object->normal, direction);

    state->offset += along;
    AddScaled(&push, direction, &object->normal, -along);
    AddScaled2(&state->velocity, &push, &state->velocity, state->speed);
    Normalize(&state->velocity, &state->speed);
}
