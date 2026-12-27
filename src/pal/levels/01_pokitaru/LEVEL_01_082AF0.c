/* RAC5 role
 * Symbol: func_082AF0
 * Name: UpdateOptionFades
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Move four blend factors toward one for enabled options and zero for disabled
 *   options in steps of 1/50.
 * Evidence: UpdateObjectPools runs this step. func_02A3F0 checks options 3, 0, 1 and 2 in
 *   that order. The visual effect of each factor is unclear.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x082CA0
 */
extern float D_001F61EC;
extern float D_001F61F0;
extern float D_001F61F4;
extern float D_001F61F8;
extern int func_02A3F0(int i);

void func_082AF0(void)
{
    if (func_02A3F0(3)) {
        D_001F61EC += (1.0f / 50.0f);
        if (D_001F61EC > 1.0f)
            D_001F61EC = 1.0f;
    } else if (D_001F61EC > 0.0f) {
        D_001F61EC -= (1.0f / 50.0f);
        if (D_001F61EC < 0.0f)
            D_001F61EC = 0.0f;
    }
    if (func_02A3F0(0)) {
        D_001F61F0 += (1.0f / 50.0f);
        if (D_001F61F0 > 1.0f)
            D_001F61F0 = 1.0f;
    } else if (D_001F61F0 > 0.0f) {
        D_001F61F0 -= (1.0f / 50.0f);
        if (D_001F61F0 < 0.0f)
            D_001F61F0 = 0.0f;
    }
    if (func_02A3F0(1)) {
        D_001F61F4 += (1.0f / 50.0f);
        if (D_001F61F4 > 1.0f)
            D_001F61F4 = 1.0f;
    } else if (D_001F61F4 > 0.0f) {
        D_001F61F4 -= (1.0f / 50.0f);
        if (D_001F61F4 < 0.0f)
            D_001F61F4 = 0.0f;
    }
    if (func_02A3F0(2)) {
        D_001F61F8 += (1.0f / 50.0f);
        if (D_001F61F8 > 1.0f)
            D_001F61F8 = 1.0f;
    } else if (D_001F61F8 > 0.0f) {
        D_001F61F8 -= (1.0f / 50.0f);
        if (D_001F61F8 < 0.0f)
            D_001F61F8 = 0.0f;
    }
}
