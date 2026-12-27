/* RAC5 role
 * Symbol: func_0754F8
 * Name: UpdateOptionFades
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Move four blend factors toward one for enabled options and zero for disabled
 *   options in steps of 1/50.
 * Evidence: UpdateObjectPools runs this step. func_027E38 checks options 3, 0, 1 and 2 in
 *   that order. The visual effect of each factor is unclear.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x075658
 */
extern float D_001A421C;
extern float D_001A4220;
extern float D_001A4224;
extern float D_001A4228;
extern int func_027E38(int i);

void func_0754F8(void)
{
    if (func_027E38(3)) {
        D_001A421C += (1.0f / 50.0f);
        if (D_001A421C > 1.0f)
            D_001A421C = 1.0f;
    } else if (D_001A421C > 0.0f) {
        D_001A421C -= (1.0f / 50.0f);
        if (D_001A421C < 0.0f)
            D_001A421C = 0.0f;
    }
    if (func_027E38(0)) {
        D_001A4220 += (1.0f / 50.0f);
        if (D_001A4220 > 1.0f)
            D_001A4220 = 1.0f;
    } else if (D_001A4220 > 0.0f) {
        D_001A4220 -= (1.0f / 50.0f);
        if (D_001A4220 < 0.0f)
            D_001A4220 = 0.0f;
    }
    if (func_027E38(1)) {
        D_001A4224 += (1.0f / 50.0f);
        if (D_001A4224 > 1.0f)
            D_001A4224 = 1.0f;
    } else if (D_001A4224 > 0.0f) {
        D_001A4224 -= (1.0f / 50.0f);
        if (D_001A4224 < 0.0f)
            D_001A4224 = 0.0f;
    }
    if (func_027E38(2)) {
        D_001A4228 += (1.0f / 50.0f);
        if (D_001A4228 > 1.0f)
            D_001A4228 = 1.0f;
    } else if (D_001A4228 > 0.0f) {
        D_001A4228 -= (1.0f / 50.0f);
        if (D_001A4228 < 0.0f)
            D_001A4228 = 0.0f;
    }
}
