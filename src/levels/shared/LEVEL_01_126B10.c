/* RAC5 role
 * Symbol: func_126B10
 * Name: MulInverseMat3Vec3
 * Kind: descriptive
 * Subsystem: Vector math / Matrix
 * Confidence: high
 * Behavior: Multiplies a vector by the inverse of a 3 by 3 matrix. It forms
 *   the nine cofactors, divides 1.0 by the determinant without a test for
 *   zero, and writes the three scaled sums to the output, which may be the
 *   same vector as the input. The last argument, 0 in the known call, is not
 *   read.
 * Evidence: The nine differences of products are the cofactors of the matrix
 *   read from the second parameter, and the determinant is formed from its
 *   first column with three of them. The input is read completely before the
 *   first store. There is no named import or caller that gives the original
 *   name.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x126B10, LEVEL_02.REL + 0x12CE48,
 *   LEVEL_03.REL + 0x124CD0 and 9 more placements of this source; 12 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x126B10 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

void func_126B10(Vec3 *out, const float m[3][3], const Vec3 *in, int unused)
{
    float m00 = m[0][0];
    float m01 = m[0][1];
    float m02 = m[0][2];
    float m10 = m[1][0];
    float m11 = m[1][1];
    float m12 = m[1][2];
    float m20 = m[2][0];
    float m21 = m[2][1];
    float m22 = m[2][2];
    float xx = m22 * m11 - m12 * m21;
    float xy = m12 * m20 - m22 * m10;
    float xz = m10 * m21 - m20 * m11;
    float yx = m02 * m21 - m22 * m01;
    float yy = m22 * m00 - m02 * m20;
    float yz = m20 * m01 - m00 * m21;
    float zx = m12 * m01 - m02 * m11;
    float zy = m02 * m10 - m12 * m00;
    float zz = m00 * m11 - m10 * m01;
    float scale = 1.0f / (m00 * xx + m10 * yx + m20 * zx);
    float x = (in->x * xx + in->y * xy + in->z * xz) * scale;
    float y = (in->x * yx + in->y * yy + in->z * yz) * scale;
    float z = (in->x * zx + in->y * zy + in->z * zz) * scale;

    out->x = x;
    out->z = z;
    out->y = y;
}
