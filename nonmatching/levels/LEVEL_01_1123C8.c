/* The sphere scan updates the selected contact while traversing the grid. The
 * divpad build produces 1244 of 1460 bytes and first differs at entry. Reopen after
 * recovering the original nested traversal and the local helper return type
 * at the other placements. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 center;
    float radius;
} Sphere;

typedef struct {
    unsigned char header[8];
    Vec3 normal;
    unsigned char unused_fields[56];
} Surface;

typedef struct {
    unsigned char header[0x0c];
    Surface *surfaces;
    const unsigned short *counts;
    const unsigned short *const *indices;
    unsigned char unknown_18[4];
    int width, height, depth;
    Vec3 step;
    Vec3 minimum;
    Vec3 maximum;
} Grid;

extern Grid *D_00206DA8;
extern int func_110D30(Surface *surface, const Sphere *sphere, Vec3 *out);
extern float sqrtf(float value);

static __inline__ int lesser(int value, int last)
{
    return value < last ? value : last;
}

static __inline__ int cell_floor(int cell, int last)
{
    if (cell < 0)
        return 0;
    return cell > last ? last : cell;
}

int func_1123C8(Sphere *sphere, Vec3 *last_point)
{
    Grid *grid = D_00206DA8;
    float radius = sphere->radius;
    Vec3 lo, hi;
    int first_x, first_y, first_z;
    int last_x, last_y, last_z;
    int x, y, z;
    int last_hit = -1;
    const float epsilon = 0.00001f;

    lo.x = -radius + sphere->center.x;
    lo.y = -radius + sphere->center.y;
    lo.z = -radius + sphere->center.z;
    hi.x = radius + sphere->center.x;
    hi.y = radius + sphere->center.y;
    hi.z = radius + sphere->center.z;

    if (hi.x < grid->minimum.x || hi.y < grid->minimum.y || hi.z < grid->minimum.z ||
        grid->maximum.x < lo.x || grid->maximum.y < lo.y || grid->maximum.z < lo.z)
        return -1;

    last_x = lesser((int)((hi.x - grid->minimum.x) / grid->step.x), grid->width - 1);
    first_x = cell_floor((int)((lo.x - grid->minimum.x) / grid->step.x), grid->width - 1);
    grid = D_00206DA8;
    last_y = lesser((int)((hi.y - grid->minimum.y) / grid->step.y), grid->height - 1);
    first_y = cell_floor((int)((lo.y - grid->minimum.y) / grid->step.y), grid->height - 1);
    grid = D_00206DA8;
    last_z = lesser((int)((hi.z - grid->minimum.z) / grid->step.z), grid->depth - 1);
    first_z = cell_floor((int)((lo.z - grid->minimum.z) / grid->step.z), grid->depth - 1);
    for (z = first_z; z <= last_z; ++z) {
        for (y = first_y; y <= last_y; ++y) {
            for (x = first_x; x <= last_x; ++x) {
                const unsigned short *indices;
                unsigned int count;
                int slot;

                grid = D_00206DA8;
                slot = x + y * grid->width + z * grid->width * grid->height;
                indices = grid->indices[slot];
                count = grid->counts[slot];
                for (; count != 0; --count, ++indices) {
                    Surface *surface = &D_00206DA8->surfaces[*indices];
                    Vec3 point;
                    if (func_110D30(surface, sphere, &point)) {
                        Vec3 delta;
                        float distance_squared;
                        float amount;

                        last_hit = *indices;
                        if (last_point)
                            *last_point = point;
                        delta.x = point.x - sphere->center.x;
                        delta.y = point.y - sphere->center.y;
                        delta.z = point.z - sphere->center.z;
                        distance_squared = (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;
                        if (epsilon <= distance_squared) {
                            float distance = sqrtf(distance_squared);
                            amount = ((distance - sphere->radius) - epsilon) / distance;
                            delta.x *= amount;
                            delta.y *= amount;
                            delta.z *= amount;
                        } else {
                            amount = sphere->radius + epsilon;
                            delta.x = amount * surface->normal.x;
                            delta.y = amount * surface->normal.y;
                            delta.z = amount * surface->normal.z;
                        }
                        sphere->center.x += delta.x;
                        sphere->center.y += delta.y;
                        sphere->center.z += delta.z;
                    }
                }
            }
        }
    }
    return last_hit;
}
