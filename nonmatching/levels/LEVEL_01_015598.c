/* USA LEVEL_01.REL:0x015598. gnu-ee-trial-divpad links 980 of 1016 bytes.
 * 246 differing words, first at +0x0. No matching credit.
 * Check the loop update order and the two separate direction-normalization blocks.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} PathPoint;

typedef struct {
    char reserved[4];
    const PathPoint *points;
    const float *segment_lengths;
    char reserved_0c[4];
    float length;
    unsigned short point_count;
} Path;

extern float sqrtf(float);

static __inline__ void copy_point(Vec3 *out, const PathPoint *point)
{
    out->x = point->x;
    out->y = point->y;
    out->z = point->z;
}

static __inline__ void step_along_segment(Vec3 *out, const PathPoint *point,
                                          float distance)
{
    Vec3 delta;
    float len_sq;
    float scale;

    delta.x = point[1].x - point[0].x;
    delta.y = point[1].y - point[0].y;
    delta.z = point[1].z - point[0].z;
    len_sq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    if (!(len_sq < 0x1p-22f)) {
        scale = distance / sqrtf(len_sq);
        delta.x *= scale;
        delta.y *= scale;
        delta.z *= scale;
    }
    out->x = point->x + delta.x;
    out->y = point->y + delta.y;
    out->z = point->z + delta.z;
}

int func_015598(float time, Vec3 *out, const Path *path, float *start,
                int *index, float *offset, int wrap)
{
    const PathPoint *points = path->points;
    int i;
    int result = 0;

    if (path->length <= time) {
        if (!wrap) {
            *start = path->length;
            *index = path->point_count - 1;
            *offset = 0.0f;
            copy_point(out, points + *index);
            return 3;
        }
        *index = 0;
        *offset = 0.0f;
        *start = 0.0f;
        time -= path->length;
    }
    if (time <= 0.0f) {
        if (!wrap) {
            *start = 0.0f;
            *index = 0;
            *offset = 0.0f;
            copy_point(out, points);
            return 4;
        }
        *index = path->point_count - 1;
        *offset = path->segment_lengths[*index];
        *start = path->length;
        time += path->length;
    }

    i = *index;
    if (*start == time) {
        step_along_segment(out, points + i, *offset);
        return 2;
    }

    if (*start < time) {
        while (*start + path->segment_lengths[i] < time) {
            *start += path->segment_lengths[i];
            ++i;
        }
    } else if (time < *start) {
        while (time < *start - path->segment_lengths[i - 1]) {
            *start -= path->segment_lengths[i - 1];
            --i;
        }
        result = 1;
    }

    *index = i;
    *offset = time - *start;
    step_along_segment(out, points + i, *offset);
    return result;
}
