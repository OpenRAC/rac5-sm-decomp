/* RAC5 role
 * Symbol: func_075C60
 * Name: UpdateOptionFades
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Move four blend factors toward one for enabled options and zero for disabled
 *   options in steps of 1/50.
 * Evidence: UpdateObjectPools runs this step. func_0277B8 checks options 3, 0, 1 and 2 in
 *   that order. The visual effect of each factor is unclear.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x075DC0
 */
extern float D_0019781C;
extern float D_00197820;
extern float D_00197824;
extern float D_00197828;
extern int func_0277B8(int i);

void func_075C60(void)
{
    if (func_0277B8(3)) {
        D_0019781C += (1.0f / 50.0f);
        if (D_0019781C > 1.0f)
            D_0019781C = 1.0f;
    } else if (D_0019781C > 0.0f) {
        D_0019781C -= (1.0f / 50.0f);
        if (D_0019781C < 0.0f)
            D_0019781C = 0.0f;
    }
    if (func_0277B8(0)) {
        D_00197820 += (1.0f / 50.0f);
        if (D_00197820 > 1.0f)
            D_00197820 = 1.0f;
    } else if (D_00197820 > 0.0f) {
        D_00197820 -= (1.0f / 50.0f);
        if (D_00197820 < 0.0f)
            D_00197820 = 0.0f;
    }
    if (func_0277B8(1)) {
        D_00197824 += (1.0f / 50.0f);
        if (D_00197824 > 1.0f)
            D_00197824 = 1.0f;
    } else if (D_00197824 > 0.0f) {
        D_00197824 -= (1.0f / 50.0f);
        if (D_00197824 < 0.0f)
            D_00197824 = 0.0f;
    }
    if (func_0277B8(2)) {
        D_00197828 += (1.0f / 50.0f);
        if (D_00197828 > 1.0f)
            D_00197828 = 1.0f;
    } else if (D_00197828 > 0.0f) {
        D_00197828 -= (1.0f / 50.0f);
        if (D_00197828 < 0.0f)
            D_00197828 = 0.0f;
    }
}
