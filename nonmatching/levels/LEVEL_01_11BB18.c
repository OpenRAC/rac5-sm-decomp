/* Clip a ray parameter against three slabs and save the entering normal. */
typedef struct {
    float x, y, z;
} Vec3;

#define CLIP_SLAB(axis, component, POS_PAD, NEG_PAD)                       \
    do {                                                                  \
        float projection = delta.x * axis->x + delta.y * axis->y         \
                         + delta.z * axis->z;                             \
        float width = extent->component;                                 \
        float speed = motion->component;                                 \
        float near_edge = projection - width;                            \
        float far_edge = projection + width;                             \
        const float epsilon = 0.00001f;                                   \
        float clipped, opposite;                                         \
                                                                          \
        if (0.0f < speed) {                                               \
            opposite = speed * latest;                                   \
            if (opposite < near_edge - epsilon)                          \
                return 0;                                                 \
            clipped = speed * earliest;                                  \
            if (clipped < near_edge - epsilon) {                          \
                earliest = (POS_PAD ? near_edge - epsilon : near_edge) / speed; \
                normal->x = -axis->x;                                    \
                normal->y = -axis->y;                                    \
                normal->z = -axis->z;                                    \
                clipped = speed * earliest;                              \
            }                                                             \
            if (far_edge + epsilon < clipped)                            \
                return 0;                                                 \
            if (far_edge + epsilon < opposite)                           \
                latest = far_edge / speed;                               \
        } else {                                                          \
            opposite = speed * earliest;                                 \
            if (opposite < near_edge - epsilon)                          \
                return 0;                                                 \
            clipped = speed * latest;                                    \
            if (clipped < near_edge - epsilon) {                          \
                latest = (NEG_PAD ? near_edge - epsilon : near_edge) / speed; \
                clipped = speed * latest;                                \
            }                                                             \
            if (far_edge + epsilon < clipped)                            \
                return 0;                                                 \
            if (far_edge + epsilon < opposite) {                         \
                earliest = far_edge / speed;                             \
                normal->x = axis->x;                                     \
                normal->y = axis->y;                                     \
                normal->z = axis->z;                                     \
            }                                                             \
        }                                                                 \
    } while (0)

int func_11BB18(float *hit, Vec3 *normal, const Vec3 *origin,
                const Vec3 *motion, const Vec3 *center, const Vec3 *extent,
                const Vec3 *axis_x, const Vec3 *axis_y, const Vec3 *axis_z,
                float latest)
{
    Vec3 delta;
    float earliest = 0.0f;

    delta.y = center->y - origin->y;
    delta.x = center->x - origin->x;
    delta.z = center->z - origin->z;
    CLIP_SLAB(axis_x, x, 1, 1);
    CLIP_SLAB(axis_y, y, 0, 0);
    CLIP_SLAB(axis_z, z, 0, 0);
    if (earliest == 0.0f) {
        normal->x = -motion->x;
        normal->y = -motion->y;
        normal->z = -motion->z;
    }
    *hit = earliest;
    return 1;
}
