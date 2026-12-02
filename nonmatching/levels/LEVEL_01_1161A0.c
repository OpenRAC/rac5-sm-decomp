/* USA LEVEL_01.REL:0x1161A0, 788 bytes. Tests a directed segment against tagged triangles in the grid and writes the first eligible intersection along the segment.
 * Pinned GCC -O2 -G0 with GNU EE as and SN ld: 772 linked bytes,
 * 132 differing words by position, first differing byte +0x26.
 * Reopen when the next source hypothesis can be tested. Verify the 1158B8 argument contract across callers, then test an alternate lifetime for the first hit and selected triangle in the traversal.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 normal;
    float offset;
} Plane;

typedef struct {
    char unknown[8];
    Plane face;
    Plane edges[3];
    union {
        unsigned int word;
        unsigned short flags;
    } tag;
} Triangle;

typedef struct {
    char unknown[0xc];
    Triangle *triangles;
    unsigned short *counts;
    unsigned short **indices;
    char unknown18[4];
    int cells[3];
} Grid;

typedef struct {
    unsigned int flags;
    int pos[3];
    int limit[3];
    int delta[3];
    float base;
    float t[3];
    float dt[3];
} Ramp;

extern int func_1158B8(Ramp *, const Vec3 *, const Vec3 *, Grid *);
extern int func_115FF8(Ramp *, float);

static inline float dot(const Vec3 *a, const Vec3 *b)
{
    return a->x*b->x + a->y*b->y + a->z*b->z;
}

int func_1161A0(float *distance, Vec3 *normal, unsigned int *tag,
                const Vec3 *origin, const Vec3 *direction, Grid *grid,
                unsigned short mask, float limit)
{
    Ramp ramp;
    Triangle *closest = 0;
    Triangle *triangles;
    float half;
    if (!func_1158B8(&ramp, origin, direction, grid))
        return 0;

    triangles = grid->triangles;
    half = limit * 0.5f;
    do {
        int cell = ramp.pos[0] + ramp.pos[1] * grid->cells[0] +
                   ramp.pos[2] * grid->cells[0] * grid->cells[1];
        unsigned short *index = grid->indices[cell];
        unsigned short *end = index + grid->counts[cell];
        for (; index != end; ++index) {
            Triangle *triangle = &triangles[*index];
            float projection, hit;
            Vec3 point;
            if (triangle->tag.flags & mask)
                continue;
            projection = dot(&triangle->face.normal, direction);
            if (__builtin_fabsf(projection) < 0.00048828125f)
                continue;
            hit = -(dot(&triangle->face.normal, origin) + triangle->face.offset) / projection;
            if (half < __builtin_fabsf(hit - half))
                continue;
            point.x = origin->x + direction->x*hit;
            point.y = origin->y + direction->y*hit;
            point.z = origin->z + direction->z*hit;
            if (0.0f < dot(&triangle->edges[0].normal, &point) + triangle->edges[0].offset ||
                0.0f < dot(&triangle->edges[1].normal, &point) + triangle->edges[1].offset ||
                0.0f < dot(&triangle->edges[2].normal, &point) + triangle->edges[2].offset)
                continue;
            half = hit * 0.5f;
            limit = hit;
            closest = triangle;
        }
    } while (func_115FF8(&ramp, limit));

    if (!closest)
        return 0;
    *distance = limit;
    *normal = closest->face.normal;
    *tag = closest->tag.word;
    return 1;
}
