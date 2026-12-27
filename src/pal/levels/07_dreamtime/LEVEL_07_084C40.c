/* RAC5 role
 * Symbol: func_084C40
 * Name: UpdateOptionFades
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Move four blend factors toward one for enabled options and zero for disabled
 *   options in steps of 1/50.
 * Evidence: UpdateObjectPools runs this step. func_02A730 checks options 3, 0, 1 and 2 in
 *   that order. The visual effect of each factor is unclear.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x084DF0
 */
extern float D_0020A4EC;
extern float D_0020A4F0;
extern float D_0020A4F4;
extern float D_0020A4F8;
extern int func_02A730(int i);

void func_084C40(void)
{
    if (func_02A730(3)) {
        D_0020A4EC += (1.0f / 50.0f);
        if (D_0020A4EC > 1.0f)
            D_0020A4EC = 1.0f;
    } else if (D_0020A4EC > 0.0f) {
        D_0020A4EC -= (1.0f / 50.0f);
        if (D_0020A4EC < 0.0f)
            D_0020A4EC = 0.0f;
    }
    if (func_02A730(0)) {
        D_0020A4F0 += (1.0f / 50.0f);
        if (D_0020A4F0 > 1.0f)
            D_0020A4F0 = 1.0f;
    } else if (D_0020A4F0 > 0.0f) {
        D_0020A4F0 -= (1.0f / 50.0f);
        if (D_0020A4F0 < 0.0f)
            D_0020A4F0 = 0.0f;
    }
    if (func_02A730(1)) {
        D_0020A4F4 += (1.0f / 50.0f);
        if (D_0020A4F4 > 1.0f)
            D_0020A4F4 = 1.0f;
    } else if (D_0020A4F4 > 0.0f) {
        D_0020A4F4 -= (1.0f / 50.0f);
        if (D_0020A4F4 < 0.0f)
            D_0020A4F4 = 0.0f;
    }
    if (func_02A730(2)) {
        D_0020A4F8 += (1.0f / 50.0f);
        if (D_0020A4F8 > 1.0f)
            D_0020A4F8 = 1.0f;
    } else if (D_0020A4F8 > 0.0f) {
        D_0020A4F8 -= (1.0f / 50.0f);
        if (D_0020A4F8 < 0.0f)
            D_0020A4F8 = 0.0f;
    }
}
