/* RAC5 role
 * Symbol: func_080178
 * Name: UpdateOptionFades
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Move four blend factors toward one for enabled options and zero for disabled
 *   options in steps of 1/50.
 * Evidence: UpdateObjectPools runs this step. func_029068 checks options 3, 0, 1 and 2 in
 *   that order. The visual effect of each factor is unclear.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x080318
 */
extern float D_001E556C;
extern float D_001E5570;
extern float D_001E5574;
extern float D_001E5578;
extern int func_029068(int i);

void func_080178(void)
{
    if (func_029068(3)) {
        D_001E556C += (1.0f / 50.0f);
        if (D_001E556C > 1.0f)
            D_001E556C = 1.0f;
    } else if (D_001E556C > 0.0f) {
        D_001E556C -= (1.0f / 50.0f);
        if (D_001E556C < 0.0f)
            D_001E556C = 0.0f;
    }
    if (func_029068(0)) {
        D_001E5570 += (1.0f / 50.0f);
        if (D_001E5570 > 1.0f)
            D_001E5570 = 1.0f;
    } else if (D_001E5570 > 0.0f) {
        D_001E5570 -= (1.0f / 50.0f);
        if (D_001E5570 < 0.0f)
            D_001E5570 = 0.0f;
    }
    if (func_029068(1)) {
        D_001E5574 += (1.0f / 50.0f);
        if (D_001E5574 > 1.0f)
            D_001E5574 = 1.0f;
    } else if (D_001E5574 > 0.0f) {
        D_001E5574 -= (1.0f / 50.0f);
        if (D_001E5574 < 0.0f)
            D_001E5574 = 0.0f;
    }
    if (func_029068(2)) {
        D_001E5578 += (1.0f / 50.0f);
        if (D_001E5578 > 1.0f)
            D_001E5578 = 1.0f;
    } else if (D_001E5578 > 0.0f) {
        D_001E5578 -= (1.0f / 50.0f);
        if (D_001E5578 < 0.0f)
            D_001E5578 = 0.0f;
    }
}
