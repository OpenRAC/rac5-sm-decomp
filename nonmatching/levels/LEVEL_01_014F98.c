/* USA LEVEL_01.REL:0x014F98. gnu-ee-trial-divpad links 888 of 844 bytes.
 * 185 differing words, first at +0x0. No matching credit.
 * Recover projection and output-vector lifetimes across the segment helper call.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} PathPoint;

typedef struct {
    char reserved[4];
    PathPoint *points;
    float *segment_lengths;
    char reserved_0c[8];
    unsigned short point_count;
} Path;

extern float func_120DB0(float *out, float *a, float *b, float *p);

static __inline__ Vec3 difference(const Vec3 *a, const Vec3 *b)
{
    Vec3 result;
    result.x = a->x - b->x;
    result.y = a->y - b->y;
    result.z = a->z - b->z;
    return result;
}

static __inline__ float dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

int func_014F98(Vec3 *out, const Path *path, const Vec3 *query, int *segment,
                float *distance, const Vec3 *direction, const float *max_distance_sq)
{
    const PathPoint *point = path->points;
    const PathPoint *next = point + 1;
    int previous_forward = -1;
    int best_index = -1;
    float best_score = 1.0e30f;
    float best_fraction;
    Vec3 best_point;
    int i;

    for (i = 0; i < path->point_count - 1; ++i, ++point, ++next) {
        Vec3 closest;
        Vec3 delta;
        Vec3 position;
        Vec3 error;
        float t = func_120DB0(&closest.x, (float *)&point->x,
                             (float *)&next->x, (float *)&query->x);
        int forward = (0.0f <= t);
        int changed = (forward != previous_forward);
        float fraction;
        float score;

        previous_forward = forward;
        if (!(0.0f <= t && t <= 1.0f) && !changed) {
            continue;
        }

        delta.x = next->x - point->x;
        delta.y = next->y - point->y;
        delta.z = next->z - point->z;
        fraction = t + __builtin_fabsf(t);
        fraction = (fraction + 2.0f - __builtin_fabsf(2.0f - fraction)) * 0.25f;
        position.x = point->x + delta.x * fraction;
        position.y = point->y + delta.y * fraction;
        position.z = point->z + delta.z * fraction;
        error = difference(query, &position);
        score = dot(&error, &error);

        if (!(score < best_score)) {
            continue;
        }
        if (direction != 0 && dot(&delta, direction) <= 0.0f) {
            continue;
        }
        if (max_distance_sq != 0) {
            error = difference(&closest, query);
            if (*max_distance_sq < dot(&error, &error)) {
                continue;
            }
        }

        best_point = closest;
        best_score = score;
        best_fraction = fraction;
        best_index = i;
    }

    if (best_index == -1) {
        return 0;
    }
    *segment = best_index;
    *distance = path->segment_lengths[best_index] * best_fraction;
    out->x = best_point.x;
    out->y = best_point.y;
    out->z = best_point.z;
    return 1;
}
