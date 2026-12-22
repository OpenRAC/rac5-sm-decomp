/* RAC5 role
 * Symbol: func_012D38
 * Name: FindClosestPathPoint
 * Kind: descriptive
 * Subsystem: Paths / Closest point
 * Confidence: high
 * Behavior: Walks the segments of a path and projects the given position on
 *   each one with func_0D98C0. Segments whose parameter lies in 0..1, or where
 *   the side changes from the previous segment, give a clamped point; the
 *   nearest one is kept if it also satisfies the optional direction (positive
 *   dot product) and the optional squared distance limit. Returns 1 with the
 *   point, the segment index and the distance along that segment, or 0 when no
 *   segment qualifies.
 * Evidence: func_0D98C0 returns the line parameter and the projected point
 *   of a segment, and the result distance is the kept parameter times the
 *   path's length table entry. The stored point is the unclamped projection,
 *   as the code copies the output of func_0D98C0.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x012D38; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x012D38 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Point;

typedef struct {
    char pad00[4];
    Point *points;
    float *lengths;
    char pad0C[8];
    unsigned short count;
} Path;

extern float func_0D98C0(Vec3 *out, Point *a, Point *b, Vec3 *c);
extern float fabsf(float x);

static __inline__ float Clamp01(float t)
{
    float twice = t + fabsf(t);

    return (twice + 2.0f - fabsf(2.0f - twice)) * 0.25f;
}

int func_012D38(Vec3 *out, Path *path, Vec3 *pos, int *outIndex, float *outDistance, Vec3 *dir, float *limit)
{
    Vec3 best;
    Vec3 hit;
    Vec3 d;
    Vec3 q;
    Vec3 e;
    float bestDist = 1e30f;
    float bestT;
    int bestIndex = -1;
    int prevSide = -1;
    Point *pts = path->points;
    int i;

    for (i = 0; i < path->count - 1; i++) {
        Point *b = &pts[i + 1];
        Point *a = &pts[i];
        float t = func_0D98C0(&hit, a, b, pos);
        int side = t >= 0.0f;
        int crossed = prevSide != side;

        prevSide = side;
        if ((t >= 0.0f && t <= 1.0f) || crossed) {
            float dist;

            t = Clamp01(t);
            d.x = b->x - a->x;
            d.y = b->y - a->y;
            d.z = b->z - a->z;
            q.x = a->x + d.x * t;
            q.y = a->y + d.y * t;
            q.z = a->z + d.z * t;
            dist = (pos->x - q.x) * (pos->x - q.x) + (pos->y - q.y) * (pos->y - q.y) + (pos->z - q.z) * (pos->z - q.z);
            if (dist < bestDist) {
                if (dir != 0) {
                    e.x = b->x - a->x;
                    e.y = b->y - a->y;
                    e.z = b->z - a->z;
                    if (e.x * dir->x + e.y * dir->y + e.z * dir->z <= 0.0f)
                        continue;
                }
                if (limit != 0) {
                    e.x = hit.x - pos->x;
                    e.y = hit.y - pos->y;
                    e.z = hit.z - pos->z;
                    if (*limit < e.x * e.x + e.y * e.y + e.z * e.z)
                        continue;
                }
                best = hit;
                bestDist = dist;
                bestT = t;
                bestIndex = i;
            }
        }
    }
    if (bestIndex == -1)
        return 0;
    *outIndex = bestIndex;
    *outDistance = path->lengths[bestIndex] * bestT;
    out->x = best.x;
    out->y = best.y;
    out->z = best.z;
    return 1;
}
