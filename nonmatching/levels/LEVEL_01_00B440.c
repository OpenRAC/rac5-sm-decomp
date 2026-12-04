/* LEVEL_01.REL:0x00B440 constructs a point at the given distances in a plane. */
typedef struct {
    float x, y, z;
} Vec3;

extern float sqrtf(float);

static inline void subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline float dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void func_00B440(Vec3 *out, const Vec3 *first, const Vec3 *reference, const Vec3 *second,
                 const Vec3 *axis, const Vec3 *side, float first_radius, float second_radius)
{
    Vec3 delta, along, across, reference_delta, center;
    float first_sq = first_radius * first_radius;
    float second_sq = second_radius * second_radius;
    float inv, span, offset, height, projection;

    subtract(&delta, second, first);
    cross(&across, axis, &delta);
    inv = 1.0f / sqrtf(dot(&across, &across));
    across.x = inv * across.x;
    across.y = inv * across.y;
    across.z = inv * across.z;
    cross(&along, &across, axis);
    span = dot(&delta, &along);
    offset = ((first_sq - second_sq) + span * span) * -0.5f / span;
    height = sqrtf(first_sq - offset * offset);

    subtract(&reference_delta, reference, second);
    projection = dot(&across, &reference_delta);
    if (projection < -0.01f || (projection < 0.01f && dot(&across, side) < 0.0f))
        height = -height;

    center.x = second->x + along.x * offset;
    center.y = second->y + along.y * offset;
    center.z = second->z + along.z * offset;
    out->x = center.x + across.x * height;
    out->y = center.y + across.y * height;
    out->z = center.z + across.z * height;
}

/* USA REL, gnu-ee-trial-divpad -O2 -G0. 20 isolated placements.
 * Representative body 792/784 bytes, 99 differing words, first difference +0x188.
 * Remaining work
 * Qualify a source explanation for the two division padding patterns, then check the second
 * sqrtf site and store order.
 */
