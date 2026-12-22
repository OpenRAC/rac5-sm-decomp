/* RAC5 role
 * Symbol: func_14E2D0
 * Name: BounceTumblingObject
 * Kind: descriptive
 * Subsystem: Physics / Bouncing objects
 * Confidence: high
 * Behavior: Handles the contact of a tumbling object with a surface. It
 *   returns 0 when the object already moves away, and 1 without change when it
 *   is slow enough to rest on a nearly flat surface. Otherwise it removes the
 *   velocity into the surface, damps the rest, moves part of the speed into a
 *   random sideways direction, scales the spin by a random factor and may
 *   reverse it, and stores the new rotation axis. It then adds half of the
 *   removed speed again as a bounce and returns 1.
 * Evidence: The fourth argument is used as the surface normal in dot and
 *   cross products. The body record holds the velocity at 8, the rotation axis
 *   at 0x14 and the spin at 0x2C. The two middle arguments are not read.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x14E2D0; one complete USA placement
 */

/* LEVEL_17.REL:0x14E2D0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[8];
    Vec3 velocity_08;
    Vec3 axis_14;
    char pad_20[0xC];
    float spin_2C;
} Body;

typedef struct {
    char pad_00[0x58];
    Body *body_58;
} Object;

extern float sqrtf(float x);
extern float fabsf(float x);
extern int rand(void);

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void AddScaled(Vec3 *d, Vec3 *a, Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void Scale(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __inline__ void Cross(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Copy3(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ float LengthSquaredXZ(Vec3 *v)
{
    return v->x * v->x + v->z * v->z;
}

static __inline__ float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float width;

    width = high - low;
    return RandomUnit() * width + low;
}

int func_14E2D0(Object *object, int a1, int a2, Vec3 *normal)
{
    Body *body;
    Vec3 side;
    float push;
    float speed;
    float length;
    float inverse;
    float kick;

    body = object->body_58;
    push = -Dot(normal, &body->velocity_08);
    if (push < 0.0f) {
        return 0;
    }
    if (normal->y >= 0.7f && body->velocity_08.y < 0.0f
        && (body->velocity_08.y >= -0.040000003f || push * 0.5f <= 0.040000003f)
        && LengthSquaredXZ(&body->velocity_08) < 0.16000001f) {
        return 1;
    }
    AddScaled(&body->velocity_08, &body->velocity_08, normal, push);
    Scale(&body->velocity_08, 0.95f);
    Cross(&side, normal, &body->velocity_08);
    speed = Length(&body->velocity_08);
    length = Dot(&side, &side);
    if (length > 0.00001f * 0.00001f) {
        inverse = 1.0f / sqrtf(length);
        Scale(&side, inverse);
        kick = RandomRange(-0.8f, 0.8f);
        Scale(&body->velocity_08, 1.0f - fabsf(kick));
        AddScaled(&body->velocity_08, &body->velocity_08, &side, speed * kick);
        if (speed <= 0.01f || fabsf(body->spin_2C) >= 0.62831855f) {
            body->spin_2C *= 0.3f;
        } else {
            body->spin_2C *= RandomRange(0.3f, 1.7f);
        }
        if (RandomUnit() < 0.3f) {
            body->spin_2C = -body->spin_2C;
        }
        Copy3(&body->axis_14, &side);
    } else {
        body->spin_2C = 0.0f;
    }
    AddScaled(&body->velocity_08, &body->velocity_08, normal, push * 0.5f);
    return 1;
}
