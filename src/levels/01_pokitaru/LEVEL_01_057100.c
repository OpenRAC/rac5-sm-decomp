/* RAC5 role
 * Symbol: func_057100
 * Name: SampleCurveAtTime
 * Kind: descriptive
 * Subsystem: Paths / Curve sampling
 * Confidence: medium
 * Behavior: Samples a point of a curve at a given distance. For a curve that
 *   func_015990 reports as closed, a distance past the end wraps to the start
 *   and a negative distance wraps to the last segment. For an open curve it
 *   returns 0 when the distance is past the end. Otherwise it writes the
 *   sampled point and returns 1, or 0 when the sampler reports result 3.
 * Evidence: func_015990 compares the first and last points of the path,
 *   func_0570C8 sums segment lengths up to an index, and func_015598 writes
 *   the three output floats. The meaning of sampler result 3 is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x057100; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x057100 */
typedef struct { float x, y, z; } Vec3;
typedef struct {
    char pad[8];
    float *arr;
    char pad2[4];
    float len;
    unsigned short n;
} Curve;

extern int func_015990(Curve *c, float eps);
extern float func_0570C8(Curve *c, int i, float sum);
extern int func_015598(Vec3 *out, Curve *c, float *a, int *b, float *d, int z, float t);

int func_057100(Vec3 *out, float t, float a, int idx, Curve *c, float d)
{
    Vec3 v;
    float f0;
    float f1;
    int n;

    if (func_015990(c, 0.0625f) != 0) {
        if (c->len <= t) {
            t = t - c->len;
            idx = 0;
            a = 0.0f;
            d = t;
        } else if (t < 0.0f) {
            f0 = func_0570C8(c, c->n - 2, 0.0f);
            a = f0;
            n = c->n;
            f1 = f0 + c->arr[n - 1];
            idx = n - 2;
            t = t + f1;
            d = t - f0;
        }
    } else if (c->len <= t) {
        return 0;
    }
    if (func_015598(&v, c, &a, &idx, &d, 0, t) == 3)
        return 0;
    *out = v;
    return 1;
}
