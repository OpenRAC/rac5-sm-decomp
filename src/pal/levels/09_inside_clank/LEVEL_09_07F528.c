/* RAC5 role
 * Symbol: func_07F528
 * Name: UpdateOptionFades
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Move four blend factors toward one for enabled options and zero for disabled
 *   options in steps of 1/50.
 * Evidence: UpdateObjectPools runs this step. func_029258 checks options 3, 0, 1 and 2 in
 *   that order. The visual effect of each factor is unclear.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x07F6D8
 */
extern float D_001DFFEC;
extern float D_001DFFF0;
extern float D_001DFFF4;
extern float D_001DFFF8;
extern int func_029258(int i);

void func_07F528(void)
{
    if (func_029258(3)) {
        D_001DFFEC += (1.0f / 50.0f);
        if (D_001DFFEC > 1.0f)
            D_001DFFEC = 1.0f;
    } else if (D_001DFFEC > 0.0f) {
        D_001DFFEC -= (1.0f / 50.0f);
        if (D_001DFFEC < 0.0f)
            D_001DFFEC = 0.0f;
    }
    if (func_029258(0)) {
        D_001DFFF0 += (1.0f / 50.0f);
        if (D_001DFFF0 > 1.0f)
            D_001DFFF0 = 1.0f;
    } else if (D_001DFFF0 > 0.0f) {
        D_001DFFF0 -= (1.0f / 50.0f);
        if (D_001DFFF0 < 0.0f)
            D_001DFFF0 = 0.0f;
    }
    if (func_029258(1)) {
        D_001DFFF4 += (1.0f / 50.0f);
        if (D_001DFFF4 > 1.0f)
            D_001DFFF4 = 1.0f;
    } else if (D_001DFFF4 > 0.0f) {
        D_001DFFF4 -= (1.0f / 50.0f);
        if (D_001DFFF4 < 0.0f)
            D_001DFFF4 = 0.0f;
    }
    if (func_029258(2)) {
        D_001DFFF8 += (1.0f / 50.0f);
        if (D_001DFFF8 > 1.0f)
            D_001DFFF8 = 1.0f;
    } else if (D_001DFFF8 > 0.0f) {
        D_001DFFF8 -= (1.0f / 50.0f);
        if (D_001DFFF8 < 0.0f)
            D_001DFFF8 = 0.0f;
    }
}
