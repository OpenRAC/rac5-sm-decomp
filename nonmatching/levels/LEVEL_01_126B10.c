/* USA LEVEL_01.REL at 0x126B10. Retained C candidate.
 * Pinned link: 292 of 300 bytes, 62 differing words, first at +0x4.
 * Reopen when this check is possible. Account for the determinant divide schedule and cofactor lifetimes.
 */
typedef struct {
    float x, y, z;
} Vec3;

void func_126B10(Vec3 *out, const float m[3][3], const Vec3 *in)
{
    float xx = m[2][2] * m[1][1] - m[1][2] * m[2][1];
    float xy = m[1][2] * m[2][0] - m[2][2] * m[1][0];
    float xz = m[1][0] * m[2][1] - m[2][0] * m[1][1];
    float yx = m[0][2] * m[2][1] - m[2][2] * m[0][1];
    float yy = m[2][2] * m[0][0] - m[0][2] * m[2][0];
    float yz = m[2][0] * m[0][1] - m[0][0] * m[2][1];
    float zx = m[1][2] * m[0][1] - m[0][2] * m[1][1];
    float zy = m[0][2] * m[1][0] - m[1][2] * m[0][0];
    float zz = m[0][0] * m[1][1] - m[1][0] * m[0][1];
    float inv_det = 1.0f / (m[0][0] * xx + m[1][0] * yx + m[2][0] * zx);
    float x = (in->x * xx + in->y * xy + in->z * xz) * inv_det;
    float y = (in->x * yx + in->y * yy + in->z * yz) * inv_det;
    float z = (in->x * zx + in->y * zy + in->z * zz) * inv_det;

    out->x = x;
    out->z = z;
    out->y = y;
}
