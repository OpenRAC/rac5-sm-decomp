/* LEVEL_15:0x12F898. Computes distances and tangents for the path points. */
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 position; float unknown_0c; } InputPoint;

typedef struct {
    Vec3 position, tangent, tangent_delta;
    float time, duration, length, inverse_length;
    unsigned int flags;
} PathPoint;

typedef struct {
    PathPoint *points;
    int count;
    float length;
} Path;

typedef struct {
    int unknown_00;
    const InputPoint *points;
    char pad_08[12];
    unsigned short count;
} InputPath;

extern void *clear_flags(void *dst, int value, unsigned int count) __asm__("memset");
extern float sqrtf(float);

static __inline__ void difference(Vec3 *delta, const Vec3 *after, const Vec3 *before)
{
    delta->x = after->x - before->x;
    delta->y = after->y - before->y;
    delta->z = after->z - before->z;
}

static __inline__ float length_squared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void scale(Vec3 *result, const Vec3 *v, float factor)
{
    result->x = v->x * factor;
    result->y = v->y * factor;
    result->z = v->z * factor;
}

void func_12F898(Path *path, const InputPath *input, float speed)
{
    const float minimum = 9.99999905e-9f;
    int count = input->count;
    const InputPoint *source = input->points;
    PathPoint *points = path->points;
    PathPoint *last;
    PathPoint *point;
    float reciprocal_speed;
    float total_length = 0.0f;
    float time = 0.0f;
    Vec3 delta;
    float squared;

    for (point = points; point != points + count; ++point, ++source) {
        point->position.x = source->position.x;
        point->position.y = source->position.y;
        point->position.z = source->position.z;
        clear_flags(&point->flags, 0, 4);
    }

    reciprocal_speed = 1.0f / speed;
    last = points + count - 1;
    for (point = points; point != last; ++point) {
        difference(&delta, &point[1].position, &point->position);
        squared = length_squared(&delta);
        point->time = time;
        if (minimum < squared) {
            float length = sqrtf(squared);
            float duration = length * reciprocal_speed;
            point->length = length;
            total_length += length;
            time += duration;
            point->duration = duration;
            point->inverse_length = 1.0f / length;
        } else {
            point->length = 0.0f;
            point->inverse_length = 0.0f;
        }
    }
    last->time = time;
    last->duration = 0.0f;
    last->length = 0.0f;
    last->inverse_length = 0.0f;

    if (count >= 3) {
        Vec3 previous = points[0].position;
        Vec3 current = points[1].position;
        Vec3 tangent = {0.0f, 1.0f, 0.0f};
        for (point = points + 1; point != last; ++point) {
            Vec3 next = point[1].position;
            difference(&delta, &next, &previous);
            squared = length_squared(&delta);
            if (minimum < squared)
                scale(&tangent, &delta, 1.0f / sqrtf(squared));
            point->tangent = tangent;
            previous = current;
            current = next;
        }
    }

    difference(&delta, &points[1].position, &points[0].position);
    squared = length_squared(&delta);
    if (minimum < squared) {
        scale(&points[0].tangent, &delta, 1.0f / sqrtf(squared));
    } else if (count >= 3) {
        points[0].tangent = points[1].tangent;
    } else {
        points[0].tangent.x = 0.0f;
        points[0].tangent.y = 1.0f;
        points[0].tangent.z = 0.0f;
    }
    difference(&delta, &last->position, &last[-1].position);
    squared = length_squared(&delta);
    if (minimum < squared)
        scale(&last->tangent, &delta, 1.0f / sqrtf(squared));
    else
        last->tangent = last[-1].tangent;

    for (point = points; point != last; ++point) {
        difference(&delta, &point[1].tangent, &point->tangent);
        scale(&point->tangent_delta, &delta, point->inverse_length);
    }
    last->tangent_delta.x = 0.0f;
    last->tangent_delta.y = 0.0f;
    last->tangent_delta.z = 0.0f;
    path->length = total_length;
}

/* pinned, 2 linked USA placements. 1460/1372 bytes, 361 differing words, first difference +0x0.
 * Reopen when the following evidence is available.
 * Recover the retail tangent and segment loop register lifetimes and test the mixed square-root and division schedule.
 */
