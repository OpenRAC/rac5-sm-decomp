/* USA LEVEL_01.REL:0x113B78, 792 bytes. Traverses a collision grid and pushes a sphere center away from intersecting triangles.
 * Pinned GCC -O2 -G0 with GNU EE as and SN ld: 804 linked bytes,
 * 180 differing words by position, first differing byte +0x0.
 * Reopen when the next source hypothesis can be tested. Review the combined quad-save and FP padding requirements and the grid-loop pointer lifetimes.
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

int func_113B78(Vec3 *center, Grid *grid, float radius)
{
    Vec3 minimum, maximum, hit, away;
    int a0, a1, da, b0, b1, db, c0, c1;
    int a, b, c;
    int found = 0;
    Triangle *triangles;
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
                    if (func_110D70(&hit, triangle, vertices, center, radius)) {
                        float squared;
                        found = 1;
                        away.x = hit.x - center->x;
                        away.y = hit.y - center->y;
                        away.z = hit.z - center->z;
                        squared = away.x*away.x + away.y*away.y + away.z*away.z;
                        if (1.0000001e-6f < squared) {
                            float factor = 1.0f - radius * (1.0f / sqrtf(squared));
                            center->z += away.z * factor;
                            center->x += away.x * factor;
                            center->y += away.y * factor;
                        } else {
                            center->x += triangle->normal.x * radius;
                            center->y += triangle->normal.y * radius;
                            center->z += triangle->normal.z * radius;
                        }
                    }
                    ++index;
                    --count;
                }
            }
        }
    }
    return found;
}
