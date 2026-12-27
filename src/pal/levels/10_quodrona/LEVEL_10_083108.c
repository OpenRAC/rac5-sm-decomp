/* RAC5 role
 * Symbol: func_083108
 * Name: UpdateOptionFades
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Move four blend factors toward one for enabled options and zero for disabled
 *   options in steps of 1/50.
 * Evidence: UpdateObjectPools runs this step. func_02A1C8 checks options 3, 0, 1 and 2 in
 *   that order. The visual effect of each factor is unclear.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0832B8
 */
extern float D_001FF1EC;
extern float D_001FF1F0;
extern float D_001FF1F4;
extern float D_001FF1F8;
extern int func_02A1C8(int i);

void func_083108(void)
{
    if (func_02A1C8(3)) {
        D_001FF1EC += (1.0f / 50.0f);
        if (D_001FF1EC > 1.0f)
            D_001FF1EC = 1.0f;
    } else if (D_001FF1EC > 0.0f) {
        D_001FF1EC -= (1.0f / 50.0f);
        if (D_001FF1EC < 0.0f)
            D_001FF1EC = 0.0f;
    }
    if (func_02A1C8(0)) {
        D_001FF1F0 += (1.0f / 50.0f);
        if (D_001FF1F0 > 1.0f)
            D_001FF1F0 = 1.0f;
    } else if (D_001FF1F0 > 0.0f) {
        D_001FF1F0 -= (1.0f / 50.0f);
        if (D_001FF1F0 < 0.0f)
            D_001FF1F0 = 0.0f;
    }
    if (func_02A1C8(1)) {
        D_001FF1F4 += (1.0f / 50.0f);
        if (D_001FF1F4 > 1.0f)
            D_001FF1F4 = 1.0f;
    } else if (D_001FF1F4 > 0.0f) {
        D_001FF1F4 -= (1.0f / 50.0f);
        if (D_001FF1F4 < 0.0f)
            D_001FF1F4 = 0.0f;
    }
    if (func_02A1C8(2)) {
        D_001FF1F8 += (1.0f / 50.0f);
        if (D_001FF1F8 > 1.0f)
            D_001FF1F8 = 1.0f;
    } else if (D_001FF1F8 > 0.0f) {
        D_001FF1F8 -= (1.0f / 50.0f);
        if (D_001FF1F8 < 0.0f)
            D_001FF1F8 = 0.0f;
    }
}
