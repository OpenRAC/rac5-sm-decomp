/* Push a sphere center clear of an oriented box when they intersect. */
typedef struct {
    float x, y, z;
} Vec3;

extern float sqrtf(float value);
extern float fabsf(float value);

static inline float dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

int func_11D530(Vec3 *point, const Vec3 *center, const Vec3 *extent,
                const Vec3 *axis_x, const Vec3 *axis_y, const Vec3 *axis_z,
                float radius, float metric)
{
    Vec3 box_x = *axis_x, box_y = *axis_y, box_z = *axis_z;
    Vec3 origin = *center;
    Vec3 delta;
    float inv = 1.0f / metric;
    float x, y, z, excess_x, excess_y, excess_z;
    float px, py, pz;
    int outside = 0;

    delta.x = point->x - origin.x;
    delta.y = point->y - origin.y;
    delta.z = point->z - origin.z;
    x = dot(&delta, &box_x) * inv;
    y = dot(&delta, &box_y) * inv;
    z = dot(&delta, &box_z) * inv;
    excess_x = fabsf(x) - extent->x;
    excess_y = fabsf(y) - extent->y;
    excess_z = fabsf(z) - extent->z;

    px = x;
    py = y;
    pz = z;
    if (0.0f < excess_x) {
        outside = 1;
        px = x < 0.0f ? -extent->x : extent->x;
    }
    if (0.0f < excess_y) {
        outside = 1;
        py = y < 0.0f ? -extent->y : extent->y;
    }
    if (0.0f < excess_z) {
        outside = 1;
        pz = z < 0.0f ? -extent->z : extent->z;
    }

    if (!outside) {
        float r = radius * sqrtf(inv);
        if (excess_y < excess_x && excess_z < excess_x) {
            px = extent->x + r;
            if (x < 0.0f)
                px = -px;
        } else if (excess_z < excess_y) {
            py = extent->y + r;
            if (y < 0.0f)
                py = -py;
        } else {
            pz = extent->z + r;
            if (z < 0.0f)
                pz = -pz;
        }
        point->z = origin.z + box_x.z * px + box_y.z * py + box_z.z * pz;
        point->x = origin.x + box_x.x * px + box_y.x * py + box_z.x * pz;
        point->y = origin.y + box_x.y * px + box_y.y * py + box_z.y * pz;
    } else {
        float ex = px - x, ey = py - y, ez = pz - z;
        Vec3 d;
        float scale;

        if (radius * radius <= (ex * ex + ey * ey + ez * ez) * metric)
            return 0;
        d.x = box_x.x * px + box_y.x * py + box_z.x * pz - delta.x;
        d.y = box_x.y * px + box_y.y * py + box_z.y * pz - delta.y;
        d.z = box_x.z * px + box_y.z * py + box_z.z * pz - delta.z;
        scale = 1.0f - radius * (1.0f / sqrtf(dot(&d, &d)));
        point->z += d.z * scale;
        point->x += d.x * scale;
        point->y += d.y * scale;
    }
    return 1;
}
