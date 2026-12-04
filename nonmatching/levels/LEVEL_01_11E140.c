/* Return the closest point on a triangle as barycentric weights and its squared distance. */
typedef struct {
    float x, y, z;
} Vec3;

extern float fabsf(float value);

static inline float dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

float func_11E140(float *weights, const Vec3 *point, const Vec3 *v0,
                  const Vec3 *v1, const Vec3 *v2)
{
    Vec3 delta, edge0, edge1;
    float a, b, c, d, e, det, s, t, q;

    delta.x = v0->x - point->x;
    delta.y = v0->y - point->y;
    delta.z = v0->z - point->z;
    edge0.x = v1->x - v0->x;
    edge0.y = v1->y - v0->y;
    edge0.z = v1->z - v0->z;
    edge1.x = v2->x - v0->x;
    edge1.y = v2->y - v0->y;
    edge1.z = v2->z - v0->z;
    a = dot(&edge0, &edge0);
    c = dot(&edge1, &edge1);
    b = dot(&edge0, &edge1);
    d = dot(&delta, &edge0);
    e = dot(&delta, &edge1);
    det = fabsf(a * c - b * b);
    s = b * e - c * d;
    t = b * d - a * e;

    if (s + t <= det) {
        if (s < 0.0f) {
            if (t < 0.0f && d < 0.0f)
                goto edge0_only;
            goto edge1_only;
        }
        if (t < 0.0f)
            goto edge0_only;
        {
            float inv_det = 1.0f / det;
            t *= inv_det;
            s *= inv_det;
        }
    } else if (s < 0.0f) {
        float lower = b + d;
        float upper = c + e;
        if (lower < upper) {
            float num = upper - lower;
            float den = (a - (b + b)) + c;
            if (den <= num)
                goto vertex1;
            s = num / den;
            t = 1.0f - s;
        } else {
            if (upper <= 0.0f)
                goto vertex2;
            goto edge1_only;
        }
    } else if (t < 0.0f) {
        float lower = b + e;
        float upper = a + d;
        if (lower < upper) {
            float num = upper - lower;
            float den = (a - (b + b)) + c;
            if (den <= num)
                goto vertex2;
            t = num / den;
            s = 1.0f - t;
        } else {
            if (upper <= 0.0f)
                goto vertex1;
            goto edge0_only;
        }
    } else {
        float num = ((c + e) - b) - d;
        float den;

        if (num <= 0.0f)
            goto vertex2;
        den = (a - (b + b)) + c;
        if (den <= num)
            goto vertex1;
        s = num / den;
        t = 1.0f - s;
    }
    q = s * (a * s + b * t + (d + d)) + t * (b * s + c * t + (e + e));
    goto emit;

edge0_only:
    t = 0.0f;
    if (0.0f <= d) {
        s = 0.0f;
        q = 0.0f;
    } else if (a <= -d) {
        goto vertex1;
    } else {
        s = -d / a;
        q = d * s;
    }
    goto emit;

edge1_only:
    s = 0.0f;
    if (0.0f <= e) {
        t = 0.0f;
        q = 0.0f;
    } else if (c <= -e) {
        goto vertex2;
    } else {
        t = -e / c;
        q = e * t;
    }
    goto emit;

vertex1:
    s = 1.0f;
    t = 0.0f;
    q = a + (d + d);
    goto emit;

vertex2:
    s = 0.0f;
    t = 1.0f;
    q = c + (e + e);

emit:
    weights[1] = s;
    weights[2] = t;
    weights[0] = (1.0f - s) - t;
    q += dot(&delta, &delta);
    return (q + fabsf(q)) * 0.5f;
}
