/* RAC5 role
 * Symbol: func_07BC00
 * Name: UpdateOptionFades
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Move four blend factors toward one for enabled options and zero for disabled
 *   options in steps of 1/50.
 * Evidence: UpdateObjectPools runs this step. func_0287D8 checks options 3, 0, 1 and 2 in
 *   that order. The visual effect of each factor is unclear.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x07BDA0
 */
extern float D_001E50EC;
extern float D_001E50F0;
extern float D_001E50F4;
extern float D_001E50F8;
extern int func_0287D8(int i);

void func_07BC00(void)
{
    if (func_0287D8(3)) {
        D_001E50EC += (1.0f / 50.0f);
        if (D_001E50EC > 1.0f)
            D_001E50EC = 1.0f;
    } else if (D_001E50EC > 0.0f) {
        D_001E50EC -= (1.0f / 50.0f);
        if (D_001E50EC < 0.0f)
            D_001E50EC = 0.0f;
    }
    if (func_0287D8(0)) {
        D_001E50F0 += (1.0f / 50.0f);
        if (D_001E50F0 > 1.0f)
            D_001E50F0 = 1.0f;
    } else if (D_001E50F0 > 0.0f) {
        D_001E50F0 -= (1.0f / 50.0f);
        if (D_001E50F0 < 0.0f)
            D_001E50F0 = 0.0f;
    }
    if (func_0287D8(1)) {
        D_001E50F4 += (1.0f / 50.0f);
        if (D_001E50F4 > 1.0f)
            D_001E50F4 = 1.0f;
    } else if (D_001E50F4 > 0.0f) {
        D_001E50F4 -= (1.0f / 50.0f);
        if (D_001E50F4 < 0.0f)
            D_001E50F4 = 0.0f;
    }
    if (func_0287D8(2)) {
        D_001E50F8 += (1.0f / 50.0f);
        if (D_001E50F8 > 1.0f)
            D_001E50F8 = 1.0f;
    } else if (D_001E50F8 > 0.0f) {
        D_001E50F8 -= (1.0f / 50.0f);
        if (D_001E50F8 < 0.0f)
            D_001E50F8 = 0.0f;
    }
}
