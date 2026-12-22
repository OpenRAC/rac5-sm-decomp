/* RAC5 role
 * Symbol: func_17F080
 * Name: BounceOffSurface
 * Kind: descriptive
 * Subsystem: Physics / Bouncing projectile
 * Confidence: high
 * Behavior: Handles a contact with a surface normal. It does nothing when
 *   the object already moves away, returns 1 (at rest) on flat ground when the
 *   object falls slowly and its flat speed is below 1.25, and otherwise
 *   removes the approach speed, damps the velocity to 95 percent, turns a
 *   random part of the speed sideways along the surface and pushes the object
 *   out by half of the approach speed.
 * Evidence: The velocity lies at 0x8 of the work record and all other data
 *   come from the normal, rand and sqrtf. The field at 0x18, cleared when the
 *   velocity is parallel to the normal, is unknown.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x17F080, LEVEL_17.REL + 0x1726C8,
 *   LEVEL_18.REL + 0x17F6B8 and 1 more placements of this source; 4 complete
 *   USA placements share this behavior
 */

/* LEVEL_16.REL:0x17F080 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[8];
    Vec3 velocity;
    char pad_14[4];
    int spin;
} Work;

typedef struct {
    char pad_00[0x58];
    Work *work;
} Actor;

extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __inline__ void AddScaled(Vec3 *v, const Vec3 *a, float k)
{
    v->x += a->x * k;
    v->y += a->y * k;
    v->z += a->z * k;
}

static __inline__ float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float FlatLengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->z * v->z;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float Random(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656613e-10f * range + low;
}

int func_17F080(Actor *actor, int a1, int a2, const Vec3 *normal)
{
    Work *work = actor->work;
    float approach;
    float speed;
    float square;
    float side;
    Vec3 tangent;

    approach = -Dot(normal, &work->velocity);
    if (approach < 0.0f)
        return 0;
    if (normal->y >= 0.7f && work->velocity.y < 0.0f && (work->velocity.y >= -0.040000003f || approach * 0.5f >= -0.040000003f)
        && FlatLengthSquared(&work->velocity) < 1.5625f)
        return 1;
    AddScaled(&work->velocity, normal, approach);
    Scale(&work->velocity, 0.95f);
    Cross(&tangent, normal, &work->velocity);
    speed = Length(&work->velocity);
    square = LengthSquared(&tangent);
    if (square > 9.9999994e-11f) {
        Scale(&tangent, 1.0f / sqrtf(square));
        side = Random(-0.8f, 0.8f);
        speed *= side;
        Scale(&work->velocity, 1.0f - fabsf(side));
        AddScaled(&work->velocity, &tangent, speed);
    } else {
        work->spin = 0;
    }
    AddScaled(&work->velocity, normal, approach * 0.5f);
    return 0;
}
