/* Intersect a ray with a finite vertical cylinder and its rounded end caps. */
typedef struct {
    float x, y, z;
} Vec3;

typedef union {
    Vec3 vector;
    float components[3];
} Position;

extern float sqrtf(float value);
extern float fabsf(float value);
extern void *memset(void *dst, int value, unsigned int size);
extern int func_11A600(float *time, float *normal, float *origin,
                       float *direction, float max_time, float radius_sq,
                       float dot, float length_sq);

int func_11CA30(float *hit, float *normal, const Vec3 *origin,
                float *direction, const Vec3 *base, float max_time,
                float radius, float height)
{
    float radius_sq = radius * radius;
    float x = origin->x - base->x;
    float y = origin->y - base->y;
    float z = origin->z - base->z;
    float dx = direction[0], dy = direction[1], dz = direction[2];
    float speed_sq = dx * dx + dz * dz;
    float dot = dx * x + dz * z;
    float dist_sq = x * x + z * z;
    float time, hit_y;

    if (speed_sq < 0.001f) {
        if (radius_sq < dist_sq)
            return 0;
        time = 0.0f;
    } else {
        float disc = dot * dot - speed_sq * (dist_sq - radius_sq);
        if (disc < 0.0f)
            return 0;
        time = (-dot - sqrtf(disc)) / speed_sq;
        if (max_time < time)
            return 0;
    }
    hit_y = dy * time + y;
    if (hit_y < 0.0f) {
        float dot3 = dot + dy * y;
        float len3 = dist_sq + y * y;
        Position relative, cap_origin;

        memset(&relative, 0, sizeof(relative));
        relative.vector.x = x;
        relative.vector.y = y;
        relative.vector.z = z;
        cap_origin = relative;
        return func_11A600(hit, normal, cap_origin.components, direction,
                           max_time, radius_sq, dot3, len3);
    }
    if (height < hit_y) {
        float cap_y = y - height;
        float dot3 = dot + dy * cap_y;
        float len3 = dist_sq + cap_y * cap_y;
        Position relative, cap_origin;

        memset(&relative, 0, sizeof(relative));
        relative.vector.x = x;
        relative.vector.y = cap_y;
        relative.vector.z = z;
        cap_origin = relative;
        return func_11A600(hit, normal, cap_origin.components, direction,
                           max_time, radius_sq, dot3, len3);
    }
    if (time < 0.0f && radius_sq < dist_sq)
        return 0;
    time = (time + fabsf(time)) * 0.5f;
    x = dx * time + x;
    z = dz * time + z;
    dist_sq = x * x + z * z;
    if (dist_sq < 0.001f) {
        normal[0] = 0.0f;
        normal[2] = 1.0f;
        normal[1] = 0.0f;
    } else {
        float inv = 1.0f / sqrtf(dist_sq);
        normal[1] = 0.0f;
        normal[2] = z * inv;
        normal[0] = x * inv;
    }
    *hit = time;
    return 1;
}
