/* USA SCUS_976.15 boot: DISPLAY_CalcFovX__Ff, 0x01E89518.
 * Observed body: 140 bytes (return and delay slot end at +0x8C); one zero
 * alignment word follows and earns no credit. The 840-byte next-label
 * interval holds further functions after it.
 * Measured 28 November 2026, -O2 -G0, independent link at the retail address:
 * - gnu-ee-trial-divpad (GNU as or Ps2EeAs alike): 144 compiled bytes, 119
 *   equal positions in the 140-byte body, first differing byte +0x70. Every
 *   instruction is retail's; retail pads the second division with one nop
 *   after the multiplication that produces its dividend, the profile pads two.
 * - gnu-ee-trial: 132 bytes (128 with Ps2EeAs), first difference +0x28; the
 *   same instructions without either division padding.
 * - pinned default route: 128 bytes, first difference +0x28.
 * Not exact; no complete-program gate, promotion or C matching credit.
 * Converts a vertical field of view to a horizontal one: twice the arc
 * tangent of the display aspect (16:9 when g_AspectRatioID is non-zero,
 * otherwise 4:3, scaled by g_AspectRatioMult) over the cotangent of half the
 * angle. The two per-branch quotients are written separately; retail merges
 * their common tail, which this spelling reproduces.
 * Reopen with a qualified division-padding rule that pads one nop after a
 * multiplication producing an operand and two nops elsewhere.
 */
extern int g_AspectRatioID;
extern float g_AspectRatioMult;
extern float tanf(float x);
extern float atan2f(float y, float x);

float DISPLAY_CalcFovX__Ff(float fov_y) {
    float x = 1.0f / tanf(fov_y * 0.5f);
    float y;

    if (g_AspectRatioID != 0)
        y = g_AspectRatioMult * 16.0f / 9.0f;
    else
        y = g_AspectRatioMult * 4.0f / 3.0f;
    return atan2f(y, x) * 2.0f;
}
