/* USA LEVEL_04.REL:127A78. Tests the two-dimensional ray against faces and corner circles of an oriented rounded rectangle.
 * Measured with gnu-ee-trial-divpad and gnu-ee-trial.
 * LEVEL_04.REL:127A78: 1148/1192 linked bytes,
 * 291 differing words, first difference +0x0.
 * LEVEL_08.REL:12CD48: 1148/1192 linked bytes,
 * 291 differing words, first difference +0x0.
 * Reopen when the following can be tested. Establish the original two-float
 * corner initializer that preserves all four memset relocations, then retry
 * the face sequence and stack layout.
 */

typedef struct {
    float v[2];
} Pair;

extern void *memset(void *dst, int value, unsigned int size);
extern int func_126280(float *out, float *p, float *d, float *c,
                       float maxT, float radiusSquared);

int func_127A78(float *out, const float *start, const float *direction,
                const float *halfSize, const float *basis, float radius, float maxT)
{
    Pair p, d, corner;
    float x = start[0] - basis[12];
    float z = start[1] - basis[14];
    float xLimit = halfSize[0] + radius;
    float zLimit = halfSize[1] + radius;
    float t, other, absOther;

    p.v[0] = basis[0] * x + basis[2] * z;
    d.v[0] = basis[0] * direction[0] + basis[2] * direction[1];
    p.v[1] = basis[8] * x + basis[10] * z;
    d.v[1] = basis[8] * direction[0] + basis[10] * direction[1];

    if (d.v[0] < -0.00001f) {
        t = (xLimit - p.v[0]) / d.v[0];
        if (t <= maxT) {
            other = p.v[1] + d.v[1] * t;
            absOther = __builtin_fabsf(other);
            if (absOther < halfSize[1] && -0.00001f <= t) {
                *out = t;
                return 2;
            }
            if (absOther < zLimit) {
                Pair c;
                memset(&c, 0, sizeof(c));
                c.v[0] = halfSize[0];
                c.v[1] = 0.0f < other ? halfSize[1] : -halfSize[1];
                corner = c;
                if (func_126280(out, p.v, d.v, corner.v, maxT, radius * radius))
                    return 2;
            }
        }
    } else if (0.00001f < d.v[0]) {
        t = (-xLimit - p.v[0]) / d.v[0];
        if (t <= maxT) {
            other = p.v[1] + d.v[1] * t;
            absOther = __builtin_fabsf(other);
            if (absOther < halfSize[1] && -0.00001f <= t) {
                *out = t;
                return 1;
            }
            if (absOther < zLimit) {
                Pair c;
                memset(&c, 0, sizeof(c));
                c.v[0] = -halfSize[0];
                c.v[1] = 0.0f < other ? halfSize[1] : -halfSize[1];
                corner = c;
                if (func_126280(out, p.v, d.v, corner.v, maxT, radius * radius))
                    return 1;
            }
        }
    }

    if (d.v[1] < -0.00001f) {
        t = (zLimit - p.v[1]) / d.v[1];
        if (t <= maxT) {
            other = p.v[0] + d.v[0] * t;
            absOther = __builtin_fabsf(other);
            if (absOther < halfSize[0] && -0.00001f <= t) {
                *out = t;
                return 4;
            }
            if (absOther < xLimit) {
                Pair c;
                memset(&c, 0, sizeof(c));
                c.v[0] = 0.0f < other ? halfSize[0] : -halfSize[0];
                c.v[1] = halfSize[1];
                corner = c;
                if (func_126280(out, p.v, d.v, corner.v, maxT, radius * radius))
                    return 4;
            }
        }
    } else if (0.00001f < d.v[1]) {
        t = (-zLimit - p.v[1]) / d.v[1];
        if (t <= maxT) {
            other = p.v[0] + d.v[0] * t;
            absOther = __builtin_fabsf(other);
            if (absOther < halfSize[0] && -0.00001f <= t) {
                *out = t;
                return 3;
            }
            if (absOther < xLimit) {
                Pair c;
                memset(&c, 0, sizeof(c));
                c.v[0] = 0.0f < other ? halfSize[0] : -halfSize[0];
                c.v[1] = -halfSize[1];
                corner = c;
                if (func_126280(out, p.v, d.v, corner.v, maxT, radius * radius))
                    return 3;
            }
        }
    }
    return 0;
}
