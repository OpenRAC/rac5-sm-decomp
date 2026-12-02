/* USA LEVEL_02.REL 0x0350F8, 260-byte candidate.
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 256 bytes, 29 differing words, first at +0x20.
 * The first difference exchanges two operands of address addition. The
 * later divergence concerns the shared correction tail and second-edge
 * FP scheduling.
 * Reopening requires a projection helper form that retains the two-float
 * stack record while reproducing the common z write and return path.
 */

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float x, z;
} Planar;

static __inline__ void SubtractXZ(Planar *delta, const Vec4 *position, const Vec4 *point)
{
    delta->x = position->x - point->x;
    delta->z = position->z - point->z;
}

typedef struct {
    char pad[4];
    Vec4 *points;
} PointList;

typedef struct {
    float x0, z0, x1, z1;
    char pad[8];
} EdgePair;

typedef struct {
    char pad[0x18];
    PointList *first, *second;
    char gap[8];
    EdgePair *edges;
} Shape;

int func_0350F8(Shape *shape, Vec4 *position, unsigned char index)
{
    Vec4 *first = &shape->first->points[index];
    Vec4 *second = shape->second->points;
    EdgePair *edge = &shape->edges[index];
    float x = position->x;
    float z = position->z;
    Planar delta;
    float d;
    int changed = 0;

    SubtractXZ(&delta, position, first);
    d = delta.z * edge->x0 - delta.x * edge->z0;
    if (d < 0.0f) {
        changed = 1;
        position->x = x + edge->z0 * d;
        position->z = z - edge->x0 * d;
    } else {
        SubtractXZ(&delta, position, &second[index]);
        d = delta.z * edge->x1 - delta.x * edge->z1;
        if (0.0f < d) {
            changed = 1;
            position->x = x + edge->z1 * d;
            position->z = z - edge->x1 * d;
        }
    }
    return changed;
}
