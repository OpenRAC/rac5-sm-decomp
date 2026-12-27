/* RAC5 role
 * Symbol: func_086078
 * Name: UpdateOptionFades
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Move four blend factors toward one for enabled options and zero for disabled
 *   options in steps of 1/50.
 * Evidence: UpdateObjectPools runs this step. func_029E98 checks options 3, 0, 1 and 2 in
 *   that order. The visual effect of each factor is unclear.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x086228
 */
extern float D_0020F6AC;
extern float D_0020F6B0;
extern float D_0020F6B4;
extern float D_0020F6B8;
extern int func_029E98(int i);

void func_086078(void)
{
    if (func_029E98(3)) {
        D_0020F6AC += (1.0f / 50.0f);
        if (D_0020F6AC > 1.0f)
            D_0020F6AC = 1.0f;
    } else if (D_0020F6AC > 0.0f) {
        D_0020F6AC -= (1.0f / 50.0f);
        if (D_0020F6AC < 0.0f)
            D_0020F6AC = 0.0f;
    }
    if (func_029E98(0)) {
        D_0020F6B0 += (1.0f / 50.0f);
        if (D_0020F6B0 > 1.0f)
            D_0020F6B0 = 1.0f;
    } else if (D_0020F6B0 > 0.0f) {
        D_0020F6B0 -= (1.0f / 50.0f);
        if (D_0020F6B0 < 0.0f)
            D_0020F6B0 = 0.0f;
    }
    if (func_029E98(1)) {
        D_0020F6B4 += (1.0f / 50.0f);
        if (D_0020F6B4 > 1.0f)
            D_0020F6B4 = 1.0f;
    } else if (D_0020F6B4 > 0.0f) {
        D_0020F6B4 -= (1.0f / 50.0f);
        if (D_0020F6B4 < 0.0f)
            D_0020F6B4 = 0.0f;
    }
    if (func_029E98(2)) {
        D_0020F6B8 += (1.0f / 50.0f);
        if (D_0020F6B8 > 1.0f)
            D_0020F6B8 = 1.0f;
    } else if (D_0020F6B8 > 0.0f) {
        D_0020F6B8 -= (1.0f / 50.0f);
        if (D_0020F6B8 < 0.0f)
            D_0020F6B8 = 0.0f;
    }
}
