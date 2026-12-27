/* RAC5 role
 * Symbol: func_0894F8
 * Name: UpdateOptionFades
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Move four blend factors toward one for enabled options and zero for disabled
 *   options in steps of 1/50.
 * Evidence: UpdateObjectPools runs this step. func_02ABB8 checks options 3, 0, 1 and 2 in
 *   that order. The visual effect of each factor is unclear.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0896A8
 */
extern float D_0020B1AC;
extern float D_0020B1B0;
extern float D_0020B1B4;
extern float D_0020B1B8;
extern int func_02ABB8(int i);

void func_0894F8(void)
{
    if (func_02ABB8(3)) {
        D_0020B1AC += (1.0f / 50.0f);
        if (D_0020B1AC > 1.0f)
            D_0020B1AC = 1.0f;
    } else if (D_0020B1AC > 0.0f) {
        D_0020B1AC -= (1.0f / 50.0f);
        if (D_0020B1AC < 0.0f)
            D_0020B1AC = 0.0f;
    }
    if (func_02ABB8(0)) {
        D_0020B1B0 += (1.0f / 50.0f);
        if (D_0020B1B0 > 1.0f)
            D_0020B1B0 = 1.0f;
    } else if (D_0020B1B0 > 0.0f) {
        D_0020B1B0 -= (1.0f / 50.0f);
        if (D_0020B1B0 < 0.0f)
            D_0020B1B0 = 0.0f;
    }
    if (func_02ABB8(1)) {
        D_0020B1B4 += (1.0f / 50.0f);
        if (D_0020B1B4 > 1.0f)
            D_0020B1B4 = 1.0f;
    } else if (D_0020B1B4 > 0.0f) {
        D_0020B1B4 -= (1.0f / 50.0f);
        if (D_0020B1B4 < 0.0f)
            D_0020B1B4 = 0.0f;
    }
    if (func_02ABB8(2)) {
        D_0020B1B8 += (1.0f / 50.0f);
        if (D_0020B1B8 > 1.0f)
            D_0020B1B8 = 1.0f;
    } else if (D_0020B1B8 > 0.0f) {
        D_0020B1B8 -= (1.0f / 50.0f);
        if (D_0020B1B8 < 0.0f)
            D_0020B1B8 = 0.0f;
    }
}
