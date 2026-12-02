/* USA LEVEL_01.REL:0x01F7D0, 328-byte displacement query.
 * The gnu-ee-trial-divpad route links all 17 reviewed placements exactly
 * with their placement-local query bindings. With the representative
 * target held fixed, the other links each differ by one word at +0x48.
 * Reopen when the local call bindings and caller types are integrated
 * and the complete program gate verifies every placement.
 */
extern float sqrtf(float x);

typedef struct Vec3 {
    float x;
    float y;
    float z;
} V3;

extern void func_01F5C8(V3 *v, int a, int b, float radius);

int func_01F7D0(V3 *out_a, V3 *out_b, V3 *p, int a, int b, float len)
{
    V3 q;
    V3 d;
    float len2;
    float t;

    q.x = p->x;
    q.y = p->y;
    q.z = p->z;
    func_01F5C8(&q, a, b, len);
    d.x = q.x - p->x;
    d.y = q.y - p->y;
    d.z = q.z - p->z;
    len2 = d.x * d.x + d.y * d.y + d.z * d.z;
    if (len2 < 2.384185791015625e-07f)
        return 0;
    out_a->x = q.x;
    out_a->y = q.y;
    out_a->z = q.z;
    t = -len / sqrtf(len2);
    out_b->x = q.x + d.x * t;
    out_b->y = q.y + d.y * t;
    out_b->z = q.z + d.z * t;
    return 1;
}
