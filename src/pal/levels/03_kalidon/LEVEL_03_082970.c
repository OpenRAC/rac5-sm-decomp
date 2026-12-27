/* RAC5 role
 * Symbol: func_082970
 * Name: UpdateOptionFades
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Move four blend factors toward one for enabled options and zero for disabled
 *   options in steps of 1/50.
 * Evidence: UpdateObjectPools runs this step. func_02A1E8 checks options 3, 0, 1 and 2 in
 *   that order. The visual effect of each factor is unclear.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x082B20
 */
extern float D_0020E86C;
extern float D_0020E870;
extern float D_0020E874;
extern float D_0020E878;
extern int func_02A1E8(int i);

void func_082970(void)
{
    if (func_02A1E8(3)) {
        D_0020E86C += (1.0f / 50.0f);
        if (D_0020E86C > 1.0f)
            D_0020E86C = 1.0f;
    } else if (D_0020E86C > 0.0f) {
        D_0020E86C -= (1.0f / 50.0f);
        if (D_0020E86C < 0.0f)
            D_0020E86C = 0.0f;
    }
    if (func_02A1E8(0)) {
        D_0020E870 += (1.0f / 50.0f);
        if (D_0020E870 > 1.0f)
            D_0020E870 = 1.0f;
    } else if (D_0020E870 > 0.0f) {
        D_0020E870 -= (1.0f / 50.0f);
        if (D_0020E870 < 0.0f)
            D_0020E870 = 0.0f;
    }
    if (func_02A1E8(1)) {
        D_0020E874 += (1.0f / 50.0f);
        if (D_0020E874 > 1.0f)
            D_0020E874 = 1.0f;
    } else if (D_0020E874 > 0.0f) {
        D_0020E874 -= (1.0f / 50.0f);
        if (D_0020E874 < 0.0f)
            D_0020E874 = 0.0f;
    }
    if (func_02A1E8(2)) {
        D_0020E878 += (1.0f / 50.0f);
        if (D_0020E878 > 1.0f)
            D_0020E878 = 1.0f;
    } else if (D_0020E878 > 0.0f) {
        D_0020E878 -= (1.0f / 50.0f);
        if (D_0020E878 < 0.0f)
            D_0020E878 = 0.0f;
    }
}
