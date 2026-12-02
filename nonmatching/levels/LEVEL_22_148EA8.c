/* USA LEVEL_22:0x148EA8. Decomposes the displacement into axial and
 * perpendicular parts, limits the perpendicular part, then updates the
 * displacement and the first position. Also observed in LEVEL_23.
 */
typedef struct {
    float x, y, z;
} Vec3;

extern Vec3 D_001752D8;

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float k)
{
    out->x = v->x * k;
    out->y = v->y * k;
    out->z = v->z * k;
}

void func_148EA8(Vec3 *start, const Vec3 *end, Vec3 *displacement, float push, float radius)
{
    Vec3 axis, parallel, normal, correction;
    float len, scale, half;
    unsigned char tiny;

    if (!start || !end || !displacement || push <= 0.0f || radius <= 0.0f)
        return;
    axis.x = end->x - start->x;
    axis.y = end->y - start->y;
    axis.z = end->z - start->z;

    tiny = __builtin_fabsf(axis.x - D_001752D8.x) <= 0.00001f
        && __builtin_fabsf(axis.y - D_001752D8.y) <= 0.00001f
        && __builtin_fabsf(axis.z - D_001752D8.z) <= 0.00001f;
    if (tiny) {
        parallel.x = D_001752D8.x;
        parallel.y = D_001752D8.y;
        parallel.z = D_001752D8.z;
    } else {
        scale = Dot(&axis, displacement) / Dot(&axis, &axis);
        Scale(&parallel, &axis, scale);
    }

    normal.x = displacement->x - parallel.x;
    normal.y = displacement->y - parallel.y;
    normal.z = displacement->z - parallel.z;
    len = __builtin_sqrtf(Dot(&normal, &normal));
    if (radius < len) {
        Scale(&normal, &normal, 1.0f - radius / len);
    } else {
        normal.x = D_001752D8.x;
        normal.y = D_001752D8.y;
        normal.z = D_001752D8.z;
    }
    if (2.384185791015625e-7f < Dot(&axis, &axis)) {
        if (0.0f <= Dot(&parallel, &axis)) {
            len = __builtin_sqrtf(Dot(&parallel, &parallel));
            half = len * 0.5f;
            if (__builtin_sqrtf(Dot(&axis, &axis)) < (len / radius) * half + half) {
                Scale(&correction, &axis, radius / __builtin_sqrtf(Dot(&axis, &axis)));
                parallel.x -= correction.x;
                parallel.y -= correction.y;
                parallel.z -= correction.z;
                goto store;
            }
        }
        Scale(&correction, &axis, push / __builtin_sqrtf(Dot(&axis, &axis)));
        parallel.x += correction.x;
        parallel.y += correction.y;
        parallel.z += correction.z;
    }
store:
    {
        float x = parallel.x + normal.x;
        displacement->x = x;
        displacement->y = parallel.y + normal.y;
        displacement->z = parallel.z + normal.z;
        start->x += x;
    }
    start->y += displacement->y;
    start->z += displacement->z;
}

/* Local comparison with gnu-ee-trial-divpad.
 * LEVEL_22 1304/1336 bytes, 313 differing words, first at +0x10.
 * LEVEL_23 1304/1336 bytes, 313 differing words, first at +0x10.
 * Reopening condition
 * Check the timing case split and alias-sensitive Vec3 stores before trying
 * a different FP lifetime formulation.
 */
