/* RAC5 role
 * Symbol: func_136430
 * Name: AdvanceAlongPath
 * Kind: descriptive
 * Subsystem: Paths / Movement
 * Confidence: high
 * Behavior: Moves a position along a path by a signed distance. The position
 *   is given by a segment index and a fraction, which is first limited to 0
 *   through 1. The function walks from point to point in the direction of the
 *   sign, with func_1363C0 giving the next index and handling wrap-around,
 *   until the remaining distance ends inside a segment. It then stores the new
 *   index and fraction, writes the point to the output and returns 1. Missing
 *   arguments, an index out of range, the end of an open path or two equal
 *   points give 0.
 * Evidence: Its accepted caller passes its path, index, fraction and
 *   distance in this order, func_1363C0 steps an index forward or backward
 *   with optional wrap, and the points are read as records of 16 bytes with
 *   three coordinates used.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x136430; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x136430 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[4];
    Vec4 *points;
    char pad08[0xC];
    unsigned short count;
} Path;

extern float sqrtf(float x);
extern double func_1BE780(float value);
extern int func_1BE2B0(double a, double b);
extern double func_1BDD20(double a, double b);
extern int func_1BE490(int);
extern int func_1363C0(int *next, int index, Path *path, int forward, int wrap);

static __inline__ const float *ClampRef(const float *value, const float *low, const float *high)
{
    if (*value < *low)
        return low;
    if (*high < *value)
        return high;
    return value;
}

static __inline__ float Clamp(const float *value, float low, float high)
{
    return *ClampRef(value, &low, &high);
}

static __inline__ void Lerp(Vec3 *d, const Vec4 *a, const Vec4 *b, float t)
{
    float s = 1.0f - t;

    d->x = a->x * s + b->x * t;
    d->y = a->y * s + b->y * t;
    d->z = a->z * s + b->z * t;
}

static __inline__ void PointAt(Vec3 *d, const Path *path, int from, int to, float t)
{
    Lerp(d, &path->points[from], &path->points[to], t);
}

static __inline__ float LengthOf(const Vec3 *a)
{
    return sqrtf(a->x * a->x + a->y * a->y + a->z * a->z);
}

static __inline__ float DistanceSquared(const Vec4 *a, const Vec4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ float Distance(const Vec4 *a, const Vec4 *b)
{
    return sqrtf(DistanceSquared(b, a));
}

static __inline__ void Subtract(Vec3 *d, const Vec4 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Copy(Vec3 *d, const Vec4 *a)
{
    d->x = a->x;
    d->y = a->y;
    d->z = a->z;
}

static __inline__ void CopyPoint(Vec3 *d, const Path *path, int index)
{
    Copy(d, &path->points[index]);
}

static __inline__ void Swap(int *a, int *b)
{
    int last = *a;

    *a = *b;
    *b = last;
}

static __inline__ void SetForward(int *forward, float distance)
{
    *forward = distance >= 0.0f;
}

int func_136430(Vec3 *out, Path *path, int *index, float *t, int wrap, float distance)
{
    int next;
    int at;
    int first;
    int forward;
    float length;
    double wide;
    double zero;
    Vec3 step;
    Vec3 pos;

    if (out == 0 || path == 0 || path->count == 0 || index == 0 || t == 0)
        return 0;
    if (*index >= path->count)
        return 0;
    SetForward(&forward, distance);
    first = *index;
    wide = func_1BE780(distance);
    zero = 0.0;
    if (func_1BE2B0(wide, zero) < 0)
        wide = func_1BDD20(zero, wide);
    distance = ((float (*)(double value))func_1BE490)(wide);
    at = first;
    next = 0;
    if (!func_1363C0(&next, at, path, forward, wrap))
        return 0;
    *t = Clamp(t, 0.0f, 1.0f);
    PointAt(&pos, path, first, next, *t);
    for (;;) {
        if (!func_1363C0(&next, at, path, forward, wrap))
            return 0;
        Subtract(&step, &path->points[next], &pos);
        length = LengthOf(&step);
        if (length <= 0.0f)
            return 0;
        if (distance < length) {
            *t = (length - distance) / Distance(&path->points[next], &path->points[at]);
            if (forward) {
                *t = 1.0f - *t;
            } else {
                Swap(&at, &next);
            }
            *index = at;
            PointAt(out, path, at, next, *t);
            return 1;
        }
        distance -= length;
        CopyPoint(&pos, path, next);
        at = next;
    }
}
