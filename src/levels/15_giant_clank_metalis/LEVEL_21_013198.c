/* RAC5 role
 * Symbol: func_013198
 * Name: FindClosestPathPoint
 * Kind: descriptive
 * Subsystem: Core / Path following
 * Confidence: high
 * Behavior: Walks the points of a path and projects a query position on
 *   every segment. A segment counts when the projection lies inside it, when
 *   the query falls in the gap after an earlier segment, or at the first
 *   point. An optional direction rejects segments that run against it. When
 *   the squared distance beats the best distance passed in, the function
 *   stores the point, the distance and the parameter clamped to zero and one,
 *   and it returns 1 with the segment index when any segment was accepted.
 * Evidence: func_0E5728 is the accepted projection of a point on a line,
 *   which returns the segment parameter and writes the point. The path record
 *   holds the point array at +4 and an unsigned short count at +0x14. The
 *   distance limit is read before it is written, so the caller provides the
 *   starting value.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x013198; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x013198 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[4];
    Vec4 *pts;
    char pad_08[0xC];
    unsigned short count;
} Path;

extern float func_0E5728(Vec3 *out, Vec4 *a, Vec4 *b, Vec3 *query);

static __inline__ void Sub(Vec3 *o, Vec3 *a, Vec3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float *Clamp(float *v, float *lo, float *hi)
{
    if (*v < *lo)
        return lo;
    if (*hi < *v)
        return hi;
    return v;
}

static __inline__ int NonNeg(float t)
{
    return 0.0f <= t;
}

int func_013198(Vec3 *out, Path *path, Vec3 *query, Vec3 *dir, float *outDist, int *outIdx, float *outT)
{
    Vec3 pt;
    Vec3 d;
    float t;
    float lo, hi;
    int last = path->count - 1;
    int i;
    int ok = 0;
    int idx = 0;
    int found = 0;
    Vec4 *pts = path->pts;
    float d2;

    t = 0.0f;
    for (i = 0; i < last; i++) {
        Vec4 *b = &pts[i + 1];
        Vec4 *a = &pts[i];

        t = func_0E5728(&pt, a, b, query);
        if ((0.0f <= t && t <= 1.0f) || (ok && t < 0.0f) || (i == last && 1.0f < t) ||
            (i == 0 && t < 0.0f)) {
            if (dir) {
                Sub(&d, (Vec3 *)b, (Vec3 *)a);
                if (Dot(&d, dir) <= 0.0f)
                    continue;
            }
            Sub(&d, &pt, query);
            d2 = Dot(&d, &d);
            if (*outDist < d2)
                continue;
            *outDist = d2;
            out->x = pt.x;
            out->y = pt.y;
            out->z = pt.z;
            lo = 0.0f;
            hi = 1.0f;
            *outT = *Clamp(&t, &lo, &hi);
            idx = i;
            found = 1;
        }
        ok = NonNeg(t);
    }
    if (!found)
        return 0;
    if (outIdx)
        *outIdx = idx;
    return 1;
}
