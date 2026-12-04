/* USA LEVEL_01.REL:0x11AFC0, retained 204-byte C attempt (2 December 2026); no matching credit.
 * Pinned route: 204 bytes, 35 equal words. Per-axis minimum and maximum
 * through half sums and absolute differences; only floating-point register
 * numbering and the load order of the second group differ.
 * Reopen with the original operand order or helper.
 */
extern float fabsf(float x);
void func_11AFC0(float *mn, float *mx, float *p, float *q, float *r, float *s)
{
    float e0 = r[0] - p[0];
    float s0 = p[0] + r[0];
    float e1 = r[1] - p[1];
    float s1 = p[1] + r[1];
    float e2 = r[2] - p[2];
    float s2 = p[2] + r[2];
    float f0 = s[0] - q[0];
    float g0 = q[0] + s[0];
    float f1 = s[1] - q[1];
    float g1 = q[1] + s[1];
    float f2 = s[2] - q[2];
    float g2 = q[2] + s[2];
    mn[0] = (s0 - fabsf(e0)) * 0.5f;
    mn[1] = (s1 - fabsf(e1)) * 0.5f;
    mn[2] = (s2 - fabsf(e2)) * 0.5f;
    mx[0] = (g0 + fabsf(f0)) * 0.5f;
    mx[1] = (g1 + fabsf(f1)) * 0.5f;
    mx[2] = (g2 + fabsf(f2)) * 0.5f;
}
