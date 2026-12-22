/* RAC5 role
 * Symbol: func_0ED038
 * Name: RotateBasisAboutAxis
 * Kind: descriptive
 * Subsystem: Vector math / Rotation
 * Confidence: high
 * Behavior: Builds the nine coefficients of the rotation around the axis (x,
 *   y, z) from the given sine and cosine, reads three basis vectors and writes
 *   each output vector as the matching linear combination of the three. All
 *   inputs are read before the first output is written.
 * Evidence: The coefficients are the products of the axis components with
 *   one minus the cosine, plus or minus the sine times the third component, as
 *   in the axis-angle rotation formula. The original name is unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0ED038, LEVEL_21.REL + 0x0ED038; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0ED038 */
typedef struct { float x, y, z; } Vec3;

void func_0ED038(Vec3 *out_a, Vec3 *out_b, Vec3 *out_c,
                 const Vec3 *basis_a, const Vec3 *basis_b, const Vec3 *basis_c,
                 float x, float y, float z, float sine, float cosine)
{
    float k;
    float kx, ky, kz;
    float sx, sy, sz;
    float xy, xz, yz;
    float xx, yy, zz;
    float xyp, xyn, xzp, xzn, yzp, yzn;
    float ax, ay, az;
    float bx, by, bz;
    float cx, cy, cz;

    ax = basis_a->x;
    ay = basis_a->y;
    az = basis_a->z;
    bx = basis_b->x;
    by = basis_b->y;
    bz = basis_b->z;
    cx = basis_c->x;
    cy = basis_c->y;
    cz = basis_c->z;
    k = 1.0f - cosine;
    ky = k * y;
    kx = k * x;
    kz = k * z;
    sx = sine * x;
    sy = sine * y;
    sz = sine * z;
    xz = kx * z;
    yz = ky * z;
    xy = kx * y;
    yzp = yz + sx;
    xzn = xz - sy;
    zz = kz * z + cosine;
    xzp = xz + sy;
    xyp = xy + sz;
    yy = ky * y + cosine;
    xx = kx * x + cosine;
    xyn = xy - sz;
    yzn = yz - sx;
    out_a->x = xx * ax + xyp * bx + xzn * cx;
    out_a->y = xx * ay + xyp * by + xzn * cy;
    out_a->z = xx * az + xyp * bz + xzn * cz;
    out_b->x = xyn * ax + yy * bx + yzp * cx;
    out_b->y = xyn * ay + yy * by + yzp * cy;
    out_b->z = xyn * az + yy * bz + yzp * cz;
    out_c->x = xzp * ax + yzn * bx + zz * cx;
    out_c->y = xzp * ay + yzn * by + zz * cy;
    out_c->z = xzp * az + yzn * bz + zz * cz;
}
