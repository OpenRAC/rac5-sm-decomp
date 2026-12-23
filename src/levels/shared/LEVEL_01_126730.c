/* RAC5 role
 * Symbol: func_126730
 * Name: InvertRotationPart
 * Kind: descriptive
 * Subsystem: Math / Matrix
 * Confidence: high
 * Behavior: Writes the inverse of the 3 by 3 part of a matrix with four
 *   floats per row. The nine cofactors are divided by the determinant. The
 *   last argument, 0 in the known call, is not read.
 * Evidence: All nine values are read before the first one is written.
 *   LEVEL_01:0x1825B0 inverts the rotation of a bone with it and passes 0 as
 *   the third argument, as the callers of the neighbouring function at
 *   LEVEL_01:0x126628 do.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x126730, LEVEL_02.REL + 0x12CA68,
 *   LEVEL_03.REL + 0x1248F0 and 9 more placements of this source; 12 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x126730 */
void func_126730(float *out, float *m, int unused)
{
    float a, b, c, d, e, f, g, h, i;
    float c0, c1, c2, o3, o4, o5, o6, o7, o8, det, inv;

    a = m[0];
    b = m[1];
    c = m[2];
    d = m[4];
    e = m[5];
    f = m[6];
    g = m[8];
    h = m[9];
    i = m[10];
    c0 = i * e - f * h;
    c1 = c * h - i * b;
    c2 = f * b - c * e;
    o3 = f * g - i * d;
    o4 = i * a - c * g;
    o5 = c * d - f * a;
    o6 = d * h - g * e;
    o7 = g * b - a * h;
    o8 = a * e - d * b;
    det = a * c0 + d * c1 + g * c2;
    inv = 1.0f / det;
    out[0] = c0 * inv;
    out[1] = c1 * inv;
    out[2] = c2 * inv;
    out[3] = o3 * inv;
    out[4] = o4 * inv;
    out[5] = o5 * inv;
    out[6] = o6 * inv;
    out[7] = o7 * inv;
    out[8] = o8 * inv;
}
