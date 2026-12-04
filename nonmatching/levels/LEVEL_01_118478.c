/* USA LEVEL_01.REL:0x118478, 812 bytes. Finds a curved-path intersection with the grid and returns time, point, normal and material.
 * Pinned GCC -O2 -G0 with GNU EE as and SN ld: 812 linked bytes,
 * 159 differing words by position, first differing byte +0x0.
 * Reopen when the next source hypothesis can be tested. Review the combined quad-save, FP padding and packed material-copy evidence, and refine the nested traversal and final point lifetimes.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct __attribute__((packed)) {
    unsigned short flags, index;
} Material;

typedef struct {
    unsigned short vertex[3];
    unsigned short reserved_06;
    Vec3 normal;
    float plane;
    float edge[3][4];
    Material material;
} Triangle;

typedef struct {
    char reserved[8];
    Vec3 *vertices;
    Triangle *triangles;
    unsigned short *counts;
    unsigned short **indices;
} Grid;

extern int func_113850(int *, int *, int *, int *, int *, int *, int *, int *,
                       Grid *, const Vec3 *, const Vec3 *);
extern int func_1178A0(float *time, Vec3 *point, const Vec3 *origin, Vec3 *direction,
                       Vec3 *acceleration, const Vec3 *plane, Triangle *triangle,
                       Vec3 *vertices, float radius, float limit, float step);
extern float sqrtf(float value);

int func_118478(float *time, Vec3 *point, Vec3 *normal, Material *material, const Vec3 *origin,
                 const Vec3 *velocity, const Vec3 *acceleration, const Vec3 *minimum,
                 const Vec3 *maximum, const Vec3 *plane, Grid *grid,
                 float radius, float limit, float step)
{
    int first_z, end_z, stride_z, first_y, end_y, stride_y, first_x, end_x;
    int z, y, x;
    float length, inverse, inverse_squared, next_limit;
    Vec3 direction, scaled_acceleration;
    Vec3 *vertices;
    Triangle *triangles;
    Triangle *hit = 0;

    if (!func_113850(&first_z, &end_z, &stride_z, &first_y, &end_y, &stride_y,
                     &first_x, &end_x, grid, minimum, maximum))
        return 0;
    length = sqrtf(sqrtf(acceleration->x * acceleration->x + acceleration->y * acceleration->y +
                         acceleration->z * acceleration->z));
    limit *= length;
    inverse = 1.0f / length;
    inverse_squared = inverse * inverse;
    direction.x = inverse * velocity->x;
    direction.y = inverse * velocity->y;
    direction.z = inverse * velocity->z;
    scaled_acceleration.x = inverse_squared * acceleration->x;
    scaled_acceleration.y = inverse_squared * acceleration->y;
    scaled_acceleration.z = inverse_squared * acceleration->z;
    vertices = grid->vertices;
    triangles = grid->triangles;
    for (z = first_z; z != end_z; z += stride_z) {
        for (y = first_y; y != end_y; y += stride_y) {
            unsigned short *counts = grid->counts + z + y;
            unsigned short **indices = grid->indices + z + y;
            for (x = first_x; x != end_x; x++) {
                unsigned int count = counts[x];
                unsigned short *index = indices[x];
                for (; count != 0; count--, index++) {
                    Triangle *triangle = &triangles[*index];
                    if (func_1178A0(&next_limit, point, origin, &direction, &scaled_acceleration,
                                    plane, triangle, vertices, radius, limit, step)) {
                        hit = triangle;
                        limit = next_limit;
                    }
                }
            }
        }
    }
    if (!hit)
        return 0;
    *time = limit * inverse;
    normal->x = hit->normal.x;
    normal->y = hit->normal.y;
    normal->z = hit->normal.z;
    *material = hit->material;
    return 1;
}
