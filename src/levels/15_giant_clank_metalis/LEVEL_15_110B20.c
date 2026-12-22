/* RAC5 role
 * Symbol: func_110B20
 * Name: AimDirectionAtPoint
 * Kind: descriptive
 * Subsystem: Vector math / Aim
 * Confidence: high
 * Behavior: Transforms a fixed point by the matrix stored in the object,
 *   subtracts the result from the given point and writes the normalized
 *   difference to the direction field of the object. The direction is left
 *   unchanged when the squared length is below about 2.4e-07.
 * Evidence: func_0EABF0 multiplies a point by a 4x3 matrix and receives the
 *   matrix at 0xDC and the constant point D_001702E0. sqrtf is the named
 *   import used as the slow path of the square root. What the object aims at
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x110B20, LEVEL_21.REL + 0x110B20; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x110B20 */
struct V3 {
    float x;
    float y;
    float z;
};
struct O {
    char pad[0xDC];
    float matrix[12];
    char pad_10C[0x238 - 0x10C];
    struct V3 dir;
};
extern float sqrtf(float x);
extern void func_0EABF0(float *out, float *matrix, float *point);
extern float D_001702E0[];

static __inline__ void normalize(struct V3 *out, struct V3 *v)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len < 2.384185791015625e-07f)) {
        float inv;

        len = sqrtf(len);
        inv = 1.0f / len;
        out->x = inv * v->x;
        out->y = inv * v->y;
        out->z = inv * v->z;
    }
}

void func_110B20(struct O *o, struct V3 *p)
{
    struct V3 a;
    struct V3 d;

    func_0EABF0(&a.x, o->matrix, D_001702E0);
    d.x = p->x - a.x;
    d.y = p->y - a.y;
    d.z = p->z - a.z;
    normalize(&o->dir, &d);
}
