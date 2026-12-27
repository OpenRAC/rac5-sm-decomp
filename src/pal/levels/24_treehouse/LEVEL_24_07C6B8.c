/* RAC5 role
 * Symbol: func_07C6B8
 * Name: UpdateOptionFades
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Move four blend factors toward one for enabled options and zero for disabled
 *   options in steps of 1/50.
 * Evidence: UpdateObjectPools runs this step. func_027930 checks options 3, 0, 1 and 2 in
 *   that order. The visual effect of each factor is unclear.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x07C808
 */
extern float D_001C6E6C;
extern float D_001C6E70;
extern float D_001C6E74;
extern float D_001C6E78;
extern int func_027930(int i);

void func_07C6B8(void)
{
    if (func_027930(3)) {
        D_001C6E6C += (1.0f / 50.0f);
        if (D_001C6E6C > 1.0f)
            D_001C6E6C = 1.0f;
    } else if (D_001C6E6C > 0.0f) {
        D_001C6E6C -= (1.0f / 50.0f);
        if (D_001C6E6C < 0.0f)
            D_001C6E6C = 0.0f;
    }
    if (func_027930(0)) {
        D_001C6E70 += (1.0f / 50.0f);
        if (D_001C6E70 > 1.0f)
            D_001C6E70 = 1.0f;
    } else if (D_001C6E70 > 0.0f) {
        D_001C6E70 -= (1.0f / 50.0f);
        if (D_001C6E70 < 0.0f)
            D_001C6E70 = 0.0f;
    }
    if (func_027930(1)) {
        D_001C6E74 += (1.0f / 50.0f);
        if (D_001C6E74 > 1.0f)
            D_001C6E74 = 1.0f;
    } else if (D_001C6E74 > 0.0f) {
        D_001C6E74 -= (1.0f / 50.0f);
        if (D_001C6E74 < 0.0f)
            D_001C6E74 = 0.0f;
    }
    if (func_027930(2)) {
        D_001C6E78 += (1.0f / 50.0f);
        if (D_001C6E78 > 1.0f)
            D_001C6E78 = 1.0f;
    } else if (D_001C6E78 > 0.0f) {
        D_001C6E78 -= (1.0f / 50.0f);
        if (D_001C6E78 < 0.0f)
            D_001C6E78 = 0.0f;
    }
}
