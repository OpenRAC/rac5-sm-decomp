/* USA LEVEL_22:0x10F910. Walks along a route by the requested distance
 * and updates the segment, fraction and interpolated position.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 xyz; float w; } Point;
typedef struct {
    char pad00[4];
    Point *points;
    char pad08[0xc];
    unsigned short count;
} Route;

extern double func_14A6F8(float);
extern int func_14A228(double, double);
extern double func_149C98(double, double);
extern float func_14A408(double);
extern int func_10F8A0(unsigned int *, unsigned int, Route *, int, int);

static __inline__ void Interpolate(Vec3 *out, const Vec3 *from, const Vec3 *to, float f)
{
    float remain = 1.0f - f;
    out->x = from->x * remain + to->x * f;
    out->y = from->y * remain + to->y * f;
    out->z = from->z * remain + to->z * f;
}

static __inline__ float Distance(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;
    return __builtin_sqrtf(x * x + y * y + z * z);
}

int func_10F910(void *output, Route *route, int *segment, float *fraction, int wrap, float step)
{
    int index, forward;
    unsigned int next = 0;
    double distance;
    float remain;
    Vec3 cursor;

    if (!output || !route || route->count == 0 || !segment || !fraction)
        return 0;
    index = *segment;
    if (route->count <= index)
        return 0;
    forward = 0.0f <= step;
    distance = func_14A6F8(step);
    if (func_14A228(distance, 0.0) < 0)
        distance = func_149C98(0.0, distance);
    remain = func_14A408(distance);

    if (func_10F8A0(&next, index, route, forward, wrap)) {
        float lo = 0.0f;
        float hi = 1.0f;
        const float *clamped = fraction;
        if (*fraction < lo)
            clamped = &lo;
        else if (hi < *fraction)
            clamped = &hi;
        *fraction = *clamped;
        Interpolate(&cursor, &route->points[index].xyz, &route->points[next].xyz, *fraction);
        while (func_10F8A0(&next, index, route, forward, wrap)) {
            float length = Distance(&route->points[next].xyz, &cursor);
            if (length <= 0.0f)
                return 0;
            if (remain < length) {
                int result = next;
                *fraction = (length - remain) /
                            Distance(&route->points[index].xyz, &route->points[next].xyz);
                if (forward) {
                    *fraction = 1.0f - *fraction;
                    result = index;
                    index = next;
                }
                next = index;
                *segment = result;
                Interpolate(output, &route->points[result].xyz, &route->points[next].xyz,
                            *fraction);
                return 1;
            }
            remain -= length;
            cursor = route->points[next].xyz;
            index = next;
        }
    }
    return 0;
}

/* Local comparison with gnu-ee-trial-divpad.
 * LEVEL_22 1004/1032 bytes, 245 differing words, first at +0x4.
 * LEVEL_23 1004/1032 bytes, 245 differing words, first at +0x4.
 * Reopening condition
 * Follow the four local double-helper calls and split the projection and
 * endpoint-clamp live ranges.
 */
