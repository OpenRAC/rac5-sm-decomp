/* RAC5 role
 * Symbol: func_10E9F0
 * Name: CollideSphereCapsule
 * Kind: descriptive
 * Subsystem: Math / Collision
 * Confidence: high
 * Behavior: Tests a sphere against a capsule whose radius goes from one
 *   value at its start to another at its end. It finds the point of the axis
 *   closest to the sphere center and the radius there and returns 0 when the
 *   distance is larger than both radii together. On contact it returns 1 and,
 *   when the pointers are given, writes the contact point on the capsule
 *   surface and the vector that moves the sphere just clear of it. When the
 *   center lies on the axis it uses a direction perpendicular to the axis
 *   instead.
 * Evidence: The capsule holds start, end, axis and two radii, the sphere a
 *   center and a radius; 1e-5 is used as tolerance and as extra gap.
 *   D_002305C8 is the up vector (0, 1, 0).
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x10E9F0; one complete USA placement
 */

/* LEVEL_03.REL:0x10E9F0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 center_00;
    float radius_0C;
} Sphere;

typedef struct {
    Vec3 start_00;
    Vec3 end_0C;
    Vec3 axis_18;
    float start_radius_24;
    float end_radius_28;
} Capsule;

extern Vec3 D_002305C8;

extern float sqrtf(float x);

static __inline__ void SetVec(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Add(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *out, Vec3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void SetScaled(Vec3 *out, float s, Vec3 *v)
{
    float x = s * v->x;
    float y = s * v->y;
    float z = s * v->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddScaled(Vec3 *out, float s, Vec3 *v, Vec3 *base)
{
    float x = s * v->x + base->x;
    float y = s * v->y + base->y;
    float z = s * v->z + base->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Cross(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float *Max(float *a, float *b)
{
    return (*a > *b) ? a : b;
}

int func_10E9F0(Capsule *capsule, Sphere *sphere, Vec3 *contact, Vec3 *push)
{
    Vec3 closest;
    Vec3 delta;
    Vec3 to_center;
    Vec3 side;
    float radius;
    float reach;
    float length_sq;
    float distance;
    float t;

    Sub(&to_center, &sphere->center_00, &capsule->start_00);
    length_sq = Dot(&capsule->axis_18, &capsule->axis_18);
    if (length_sq > 1e-05f) {
        t = Dot(&to_center, &capsule->axis_18);
        if (t <= 0.0f) {
            closest = capsule->start_00;
            radius = capsule->start_radius_24;
            delta = to_center;
        } else if (t >= length_sq) {
            closest = capsule->end_0C;
            radius = capsule->end_radius_28;
            Sub(&delta, &sphere->center_00, &closest);
        } else {
            t = t / length_sq;
            radius = (capsule->end_radius_28 - capsule->start_radius_24) * t + capsule->start_radius_24;
            Scale(&closest, &capsule->axis_18, t);
            Add(&closest, &closest, &capsule->start_00);
            Sub(&delta, &sphere->center_00, &closest);
        }
    } else {
        radius = *Max(&capsule->start_radius_24, &capsule->end_radius_28);
        closest = capsule->start_00;
        delta = to_center;
    }
    reach = radius + sphere->radius_0C;
    length_sq = Dot(&delta, &delta);
    if (length_sq > reach * reach) {
        return 0;
    }
    if (contact == 0 && push == 0) {
        return 1;
    }
    if (length_sq > 1e-05f) {
        distance = sqrtf(length_sq);
        if (contact != 0) {
            AddScaled(contact, radius / distance, &delta, &closest);
        }
        if (push != 0) {
            SetScaled(push, (reach + 1e-05f) / distance - 1.0f, &delta);
        }
    } else {
        side = D_002305C8;
        Cross(&delta, &side, &capsule->axis_18);
        length_sq = Dot(&delta, &delta);
        if (length_sq > 1e-05f) {
            distance = sqrtf(length_sq);
        } else {
            distance = 1.0f;
            SetVec(&delta, 1.0f, 0.0f, 0.0f);
        }
        if (contact != 0) {
            AddScaled(contact, radius / distance, &delta, &closest);
        }
        if (push != 0) {
            SetScaled(push, (reach + 1e-05f) / distance, &delta);
        }
    }
    return 1;
}
