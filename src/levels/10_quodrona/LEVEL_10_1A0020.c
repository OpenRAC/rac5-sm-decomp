/* RAC5 role
 * Symbol: func_1A0020
 * Name: MoveAlongCurve
 * Kind: descriptive
 * Subsystem: Movement / Curves
 * Confidence: high
 * Behavior: Moves an object along a cubic Bezier curve. It clamps the
 *   elapsed share of the duration to 0..1, blends the four control points with
 *   the cubic weights, and turns the object's forward axis to the normalized
 *   step from its old position. The up axis is rebuilt from forward and right
 *   and normalized, right is rebuilt from up and forward, and the new position
 *   is stored.
 * Evidence: The weights are t cubed, 3(1-t)t^2, 3(1-t)^2 t and (1-t) cubed
 *   on four consecutive points at 0x5C, so the curve runs from the last point
 *   to the first as time goes from zero to one. The owner class is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1A0020; one complete USA placement
 */

/* LEVEL_10.REL:0x1A0020 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char unknown_00[0x5C];
    Vec3 control[4];
    float duration;
} PathState;

typedef struct {
    Vec3 right;
    float unknown_0C;
    Vec3 up;
    float unknown_1C;
    Vec3 forward;
    float unknown_2C;
    Vec3 position;
    unsigned char unknown_3C[0x1C];
    PathState *path;
    unsigned char unknown_5C[0x14];
    float elapsed;
} Actor;

extern float sqrtf(float);

static __inline__ const float *Clamp(const float *v, const float *lo, const float *hi)
{
    return *v < *lo ? lo : *hi < *v ? hi : v;
}

static __inline__ void scale(Vec3 *out, Vec3 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void add_scaled(Vec3 *out, Vec3 *v, float k)
{
    out->x += v->x * k;
    out->y += v->y * k;
    out->z += v->z * k;
}

static __inline__ void cross(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float length_squared(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void subtract(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void copy(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void normalize(Vec3 *out, Vec3 *v)
{
    float k;

    k = sqrtf(length_squared(v));
    k = 1.0f / k;
    scale(out, v, k);
}

void func_1A0020(Actor *actor)
{
    PathState *path = actor->path;
    Vec3 position, delta;
    float raw = actor->elapsed / path->duration, lo = 0.0f, hi = 1.0f;
    float t = *Clamp(&raw, &lo, &hi);
    float u = 1.0f - t;
    float three_u = u * 3.0f;
    float first = (t * t) * t;
    float second = (three_u * t) * t;
    float third = (three_u * u) * t;
    float fourth = (u * u) * u;

    scale(&position, &path->control[0], first);
    add_scaled(&position, &path->control[1], second);
    add_scaled(&position, &path->control[2], third);
    add_scaled(&position, &path->control[3], fourth);
    subtract(&delta, &position, &actor->position);
    normalize(&actor->forward, &delta);
    cross(&actor->up, &actor->forward, &actor->right);
    normalize(&actor->up, &actor->up);
    cross(&actor->right, &actor->up, &actor->forward);
    copy(&actor->position, &position);
}
