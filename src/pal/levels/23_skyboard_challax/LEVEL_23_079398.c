/* RAC5 role
 * Symbol: func_079398
 * Name: UpdateOptionFades
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Move four blend factors toward one for enabled options and zero for disabled
 *   options in steps of 1/50.
 * Evidence: UpdateObjectPools runs this step. func_027F60 checks options 3, 0, 1 and 2 in
 *   that order. The visual effect of each factor is unclear.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0794D8
 */
extern float D_001C95EC;
extern float D_001C95F0;
extern float D_001C95F4;
extern float D_001C95F8;
extern int func_027F60(int i);

void func_079398(void)
{
    if (func_027F60(3)) {
        D_001C95EC += (1.0f / 50.0f);
        if (D_001C95EC > 1.0f)
            D_001C95EC = 1.0f;
    } else if (D_001C95EC > 0.0f) {
        D_001C95EC -= (1.0f / 50.0f);
        if (D_001C95EC < 0.0f)
            D_001C95EC = 0.0f;
    }
    if (func_027F60(0)) {
        D_001C95F0 += (1.0f / 50.0f);
        if (D_001C95F0 > 1.0f)
            D_001C95F0 = 1.0f;
    } else if (D_001C95F0 > 0.0f) {
        D_001C95F0 -= (1.0f / 50.0f);
        if (D_001C95F0 < 0.0f)
            D_001C95F0 = 0.0f;
    }
    if (func_027F60(1)) {
        D_001C95F4 += (1.0f / 50.0f);
        if (D_001C95F4 > 1.0f)
            D_001C95F4 = 1.0f;
    } else if (D_001C95F4 > 0.0f) {
        D_001C95F4 -= (1.0f / 50.0f);
        if (D_001C95F4 < 0.0f)
            D_001C95F4 = 0.0f;
    }
    if (func_027F60(2)) {
        D_001C95F8 += (1.0f / 50.0f);
        if (D_001C95F8 > 1.0f)
            D_001C95F8 = 1.0f;
    } else if (D_001C95F8 > 0.0f) {
        D_001C95F8 -= (1.0f / 50.0f);
        if (D_001C95F8 < 0.0f)
            D_001C95F8 = 0.0f;
    }
}
