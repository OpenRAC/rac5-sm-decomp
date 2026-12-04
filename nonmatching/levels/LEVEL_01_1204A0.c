/* Clip the ray's open parameter range against the three projected bounds. */
extern int func_1200E8(float linear, float quadratic, float min, float max,
                       float *range);

typedef struct {
    float x, y, z;
} Vec3;

typedef union {
    float endpoints[8];
    struct {
        float lo, hi;
    } pair[4];
} Intervals;

static inline int clip(Intervals *ranges, int count, float a, float b,
                       float lo, float hi)
{
    int i = 0;
    int slot = 0;

    do {
        int remaining = func_1200E8(a, b, lo, hi, &ranges->endpoints[2 * slot]);
        if (remaining == 2)
            return 2;
        if (remaining == 0) {
            if (count == 1)
                return 0;
            --count;
            ranges->pair[slot] = ranges->pair[count];
        } else {
            ++slot;
            ++i;
        }
    } while (i != count);
    return count;
}

int func_1204A0(float *hit, const Vec3 *origin, const Vec3 *linear,
                const Vec3 *quadratic, const Vec3 *center, const Vec3 *extent,
                float last)
{
    Intervals intervals;
    float x = center->x - origin->x;
    float y = center->y - origin->y;
    float z = center->z - origin->z;
    int count, second;
    float first;

    intervals.endpoints[0] = 0.0f;
    intervals.endpoints[1] = last;
    count = clip(&intervals, 1, linear->x, quadratic->x, x - extent->x, x + extent->x);
    if (count == 0)
        return 0;
    count = clip(&intervals, count, linear->z, quadratic->z, z - extent->z, z + extent->z);
    if (count == 0)
        return 0;
    count = clip(&intervals, count, linear->y, quadratic->y, y - extent->y, y + extent->y);
    if (count == 0)
        return 0;

    second = count == 2 && intervals.endpoints[2] < intervals.endpoints[3]
                        && 0.0f < intervals.endpoints[2];
    first = intervals.endpoints[0];
    if (first < intervals.endpoints[1] && 0.0f < first) {
        *hit = second && intervals.endpoints[2] < first ? intervals.endpoints[2] : first;
        return 1;
    }
    if (second) {
        *hit = intervals.endpoints[2];
        return 1;
    }
    return 0;
}
