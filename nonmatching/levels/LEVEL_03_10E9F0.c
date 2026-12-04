/* USA LEVEL_03.REL:10E9F0. Tests a sphere against a segment with independently specified endpoint radii.
 * Measured with pinned and gnu-ee-trial.
 * LEVEL_03.REL:10E9F0: 1056/1196 linked bytes,
 * 285 differing words, first difference +0x0.
 * Reopen when the following can be tested. Recover the original closest-
 * point helper and the exact stores to the optional contact output.
 */

struct Vector3 {
    float x, y, z;
};

struct Sphere {
    struct Vector3 center;
    float radius;
};

struct Segment {
    struct Vector3 start;
    struct Vector3 end;
    struct Vector3 direction;
    float startRadius;
    float endRadius;
};

extern const struct Vector3 D_002305C8;
extern float sqrtf(float x);

static __inline__ float Dot(const struct Vector3 *a, const struct Vector3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Subtract(struct Vector3 *out, const struct Vector3 *a, const struct Vector3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

int func_10E9F0(const struct Segment *seg, const struct Sphere *sphere,
                 struct Vector3 *contact, struct Vector3 *separation)
{
    struct Vector3 center, delta;
    float radius, combinedRadius, axisLength2, distance2, scale;

    Subtract(&delta, &sphere->center, &seg->start);
    axisLength2 = Dot(&seg->direction, &seg->direction);
    if (1.0e-5f < axisLength2) {
        float fraction = Dot(&delta, &seg->direction);
        if (fraction <= 0.0f) {
            center = seg->start;
            radius = seg->startRadius;
        } else if (axisLength2 <= fraction) {
            center = seg->end;
            Subtract(&delta, &sphere->center, &center);
            radius = seg->endRadius;
        } else {
            fraction /= axisLength2;
            radius = seg->startRadius + (seg->endRadius - seg->startRadius) * fraction;
            center.x = seg->start.x + fraction * seg->direction.x;
            center.y = seg->start.y + fraction * seg->direction.y;
            center.z = seg->start.z + fraction * seg->direction.z;
            Subtract(&delta, &sphere->center, &center);
        }
    } else {
        const float *larger = &seg->endRadius;
        if (seg->endRadius < seg->startRadius)
            larger = &seg->startRadius;
        radius = *larger;
        center = seg->start;
    }

    combinedRadius = radius + sphere->radius;
    distance2 = Dot(&delta, &delta);
    if (combinedRadius * combinedRadius < distance2)
        return 0;
    if (contact == 0 && separation == 0)
        return 1;

    if (1.0e-5f < distance2) {
        float distance = sqrtf(distance2);
        if (contact) {
            scale = radius / distance;
            contact->z = center.z + scale * delta.z;
            contact->x = center.x + scale * delta.x;
            contact->y = center.y + scale * delta.y;
        }
        if (separation == 0)
            return 1;
        scale = (combinedRadius + 1.0e-5f) / distance - 1.0f;
    } else {
        float distance;
        struct Vector3 fallback = D_002305C8;
        delta.x = fallback.y * seg->direction.z - fallback.z * seg->direction.y;
        delta.y = fallback.z * seg->direction.x - fallback.x * seg->direction.z;
        delta.z = fallback.x * seg->direction.y - fallback.y * seg->direction.x;
        distance2 = Dot(&delta, &delta);
        if (1.0e-5f < distance2) {
            distance = sqrtf(distance2);
        } else {
            distance = 1.0f;
            delta.x = 1.0f;
            delta.y = 0.0f;
            delta.z = 0.0f;
        }
        if (contact) {
            scale = radius / distance;
            contact->z = center.z + scale * delta.z;
            contact->x = center.x + scale * delta.x;
            contact->y = center.y + scale * delta.y;
        }
        if (separation == 0)
            return 1;
        scale = (combinedRadius + 1.0e-5f) / distance;
    }
    separation->z = scale * delta.z;
    separation->x = scale * delta.x;
    separation->y = scale * delta.y;
    return 1;
}
