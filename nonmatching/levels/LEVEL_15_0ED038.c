/* USA LEVEL_15 / LEVEL_21, 0x0ED038, 416-byte body.
 * Isolated SN link with pinned/gnu-ee-trial and -O2 -G0.
 * 416 linked bytes, 86 differing words, first difference +0x8.
 * Resolve ownership of the 120 bytes after the complete return, then recover
 * coefficient evaluation lifetimes and FP scheduling.
 */
typedef struct { float x, y, z; } Vec3;


void func_0ED038(Vec3 *out_a, Vec3 *out_b, Vec3 *out_c,
                 const Vec3 *basis_a, const Vec3 *basis_b, const Vec3 *basis_c,
                 float x, float y, float z, float sine, float cosine)
{
    float k = 1.0f - cosine;
    float kx = k * x;
    float ky = k * y;
    float kz = k * z;
    float sx = sine * x;
    float sy = sine * y;
    float sz = sine * z;
    float xy = kx * y;
    float xz = kx * z;
    float yz = ky * z;
    float xx = kx * x + cosine;
    float yy = ky * y + cosine;
    float zz = kz * z + cosine;
    float xy_positive = xy + sz;
    float xy_negative = xy - sz;
    float xz_positive = xz + sy;
    float xz_negative = xz - sy;
    float yz_positive = yz + sx;
    float yz_negative = yz - sx;
    float ax = basis_a->x, ay = basis_a->y, az = basis_a->z;
    float bx = basis_b->x, by = basis_b->y, bz = basis_b->z;
    float cx = basis_c->x, cy = basis_c->y, cz = basis_c->z;

    out_a->x = xx * ax + xy_positive * bx + xz_negative * cx;
    out_a->y = xx * ay + xy_positive * by + xz_negative * cy;
    out_a->z = xx * az + xy_positive * bz + xz_negative * cz;
    out_b->x = xy_negative * ax + yy * bx + yz_positive * cx;
    out_b->y = xy_negative * ay + yy * by + yz_positive * cy;
    out_b->z = xy_negative * az + yy * bz + yz_positive * cz;
    out_c->x = xz_positive * ax + yz_negative * bx + zz * cx;
    out_c->y = xz_positive * ay + yz_negative * by + zz * cy;
    out_c->z = xz_positive * az + yz_negative * bz + zz * cz;
}
