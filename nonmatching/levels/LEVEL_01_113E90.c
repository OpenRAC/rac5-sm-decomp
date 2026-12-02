/* USA LEVEL_01.REL:0x113E90, 748 bytes. Finds the closest eligible point on a triangle shared by the grid cells and stores hit outputs.
 * Pinned GCC -O2 -G0 with GNU EE as and SN ld: 748 linked bytes,
 * 169 differing words by position, first differing byte +0x4.
 * Reopen when the next source hypothesis can be tested. Recover traversal pointer and float live ranges, then compare the actual named sqrtf fallback against a measured level FP route.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char unknown[8];
    Vec3 normal;
    float plane;
    float edge[3][4];
    union {
        unsigned int word;
        unsigned short flags;
    } tag;
} Triangle;

typedef struct {
    char unknown[8];
    Vec3 *vertices;
    Triangle *triangles;
    unsigned short *counts;
    unsigned short **indices;
} Grid;

extern int func_113850(int *, int *, int *, int *, int *, int *, int *, int *,
                       Grid *, const Vec3 *, const Vec3 *);
extern int func_110D70(Vec3 *point, Triangle *triangle, Vec3 *vertices,
                       const Vec3 *center, float radius);

extern float sqrtf(float);

int func_113E90(float *distance, Vec3 *point, Vec3 *normal, unsigned int *tag,
                const Vec3 *center, Grid *grid, unsigned int mask, float radius)
{
    Vec3 minimum, maximum;
    int a0, a1, da, b0, b1, db, c0, c1;
    int a, b, c;
    Triangle *triangles;
    Triangle *closest = 0;
    Vec3 *vertices;

    minimum.x = center->x - radius;
    minimum.y = center->y - radius;
    minimum.z = center->z - radius;
    maximum.x = center->x + radius;
    maximum.y = center->y + radius;
    maximum.z = center->z + radius;
    if (!func_113850(&a0, &a1, &da, &b0, &b1, &db, &c0, &c1, grid, &minimum, &maximum))
        return 0;

    triangles = grid->triangles;
    vertices = grid->vertices;
    for (a = a0; a != a1; a += da) {
        for (b = b0; b != b1; b += db) {
            unsigned short *counts = grid->counts + a + b;
            unsigned short **indices = grid->indices + a + b;
            for (c = c0; c != c1; ++c) {
                unsigned short *index = indices[c];
                unsigned int count = counts[c];
                while (count != 0) {
                    Triangle *triangle = &triangles[*index];
                    if (!(triangle->tag.flags & mask) &&
                        func_110D70(point, triangle, vertices, center, radius)) {
                        Vec3 difference;
                        difference.x = point->x - center->x;
                        difference.y = point->y - center->y;
                        difference.z = point->z - center->z;
                        radius = sqrtf(difference.x*difference.x + difference.y*difference.y +
                                       difference.z*difference.z);
                        closest = triangle;
                    }
                    ++index;
                    --count;
                }
            }
        }
    }

    if (!closest)
        return 0;
    *distance = radius;
    *normal = closest->normal;
    *tag = closest->tag.word;
    return 1;
}
