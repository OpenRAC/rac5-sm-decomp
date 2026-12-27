/* RAC5 role
 * Symbol: func_074B68
 * Name: UpdateOptionFades
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Move four blend factors toward one for enabled options and zero for disabled
 *   options in steps of 1/50.
 * Evidence: UpdateObjectPools runs this step. func_0273E8 checks options 3, 0, 1 and 2 in
 *   that order. The visual effect of each factor is unclear.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x074CC8
 */
extern float D_001A569C;
extern float D_001A56A0;
extern float D_001A56A4;
extern float D_001A56A8;
extern int func_0273E8(int i);

void func_074B68(void)
{
    if (func_0273E8(3)) {
        D_001A569C += (1.0f / 50.0f);
        if (D_001A569C > 1.0f)
            D_001A569C = 1.0f;
    } else if (D_001A569C > 0.0f) {
        D_001A569C -= (1.0f / 50.0f);
        if (D_001A569C < 0.0f)
            D_001A569C = 0.0f;
    }
    if (func_0273E8(0)) {
        D_001A56A0 += (1.0f / 50.0f);
        if (D_001A56A0 > 1.0f)
            D_001A56A0 = 1.0f;
    } else if (D_001A56A0 > 0.0f) {
        D_001A56A0 -= (1.0f / 50.0f);
        if (D_001A56A0 < 0.0f)
            D_001A56A0 = 0.0f;
    }
    if (func_0273E8(1)) {
        D_001A56A4 += (1.0f / 50.0f);
        if (D_001A56A4 > 1.0f)
            D_001A56A4 = 1.0f;
    } else if (D_001A56A4 > 0.0f) {
        D_001A56A4 -= (1.0f / 50.0f);
        if (D_001A56A4 < 0.0f)
            D_001A56A4 = 0.0f;
    }
    if (func_0273E8(2)) {
        D_001A56A8 += (1.0f / 50.0f);
        if (D_001A56A8 > 1.0f)
            D_001A56A8 = 1.0f;
    } else if (D_001A56A8 > 0.0f) {
        D_001A56A8 -= (1.0f / 50.0f);
        if (D_001A56A8 < 0.0f)
            D_001A56A8 = 0.0f;
    }
}
