/* RAC5 role
 * Symbol: func_166CF0
 * Name: BounceThrownBody
 * Kind: descriptive
 * Subsystem: Weapons / Thrown bodies
 * Confidence: medium
 * Behavior: Handles the contact of a thrown body with a surface normal. It
 *   returns 0 when the body already moves away from the surface. On ground
 *   that is nearly flat, a body that falls slowly and has little ground speed
 *   comes to rest and 1 is returned at once. Otherwise the velocity is
 *   reflected in two steps and damped by 0.95, part of it is turned at random
 *   into a sideways push along the axis across the normal and the velocity,
 *   and the spin is lowered or varied, sometimes with its sign changed. The
 *   new spin axis is stored.
 * Evidence: The normal is multiplied with the negative dot product of normal
 *   and velocity, and rand is scaled by 4.656613e-10 to the ranges -0.8 to 0.8
 *   and 0.3 to 1.7. Which objects use the handler is unknown.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x166CF0; one complete USA placement
 */

/* LEVEL_16.REL:0x166CF0 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Body {
    int w00;
    Vec3 velocity;
    Vec3 axis;
    float spin;
} Body;

typedef struct Obj {
    char pad_00[0x58];
    Body *body;
} Obj;

extern float sqrtf(float x);
extern float fabsf(float x);
extern int rand(void);

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(Vec3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void AddScale(Vec3 *v, const Vec3 *b, float s)
{
    v->x += b->x * s;
    v->y += b->y * s;
    v->z += b->z * s;
}

static __inline__ float LengthSquaredXZ(const Vec3 *v)
{
    return v->x * v->x + v->z * v->z;
}

static __inline__ float Random01(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float Random(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656612873077393e-10f * range + low;
}

int func_166CF0(Obj *o, int unused1, int unused2, const Vec3 *normal)
{
    Body *body = o->body;
    Vec4 axis;
    float push;
    float speed;
    float squared;
    float length;
    float side;

    push = -Dot(normal, &body->velocity);
    if (push < 0.0f)
        return 0;
    if (normal->y >= 0.7f && body->velocity.y < 0.0f
        && (body->velocity.y >= -0.040000003f || push * 0.5f <= 0.040000003f)
        && LengthSquaredXZ(&body->velocity) < 0.16000001f)
        return 1;
    AddScale(&body->velocity, normal, push);
    Scale(&body->velocity, 0.95f);
    Cross((Vec3 *)&axis, normal, &body->velocity);
    speed = Length(&body->velocity);
    squared = Dot((Vec3 *)&axis, (Vec3 *)&axis);
    if (squared > 9.9999994e-11f) {
        length = sqrtf(squared);
        Scale((Vec3 *)&axis, 1.0f / length);
        side = Random(-0.8f, 0.8f);
        Scale(&body->velocity, 1.0f - fabsf(side));
        AddScale(&body->velocity, (Vec3 *)&axis, speed * side);
        if (speed <= 0.01f || fabsf(body->spin) >= 0.62831855f)
            body->spin *= 0.3f;
        else
            body->spin *= Random(0.3f, 1.7f);
        if (Random01() < 0.3f)
            body->spin = -body->spin;
        Copy(&body->axis, (Vec3 *)&axis);
    } else {
        body->spin = 0.0f;
    }
    AddScale(&body->velocity, normal, push * 0.5f);
    return 1;
}
