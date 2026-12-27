/* RAC5 role
 * Symbol: func_075678
 * Name: UpdateOptionFades
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Move four blend factors toward one for enabled options and zero for disabled
 *   options in steps of 1/50.
 * Evidence: UpdateObjectPools runs this step. func_0279E0 checks options 3, 0, 1 and 2 in
 *   that order. The visual effect of each factor is unclear.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0757D8
 */
extern float D_001A539C;
extern float D_001A53A0;
extern float D_001A53A4;
extern float D_001A53A8;
extern int func_0279E0(int i);

void func_075678(void)
{
    if (func_0279E0(3)) {
        D_001A539C += (1.0f / 50.0f);
        if (D_001A539C > 1.0f)
            D_001A539C = 1.0f;
    } else if (D_001A539C > 0.0f) {
        D_001A539C -= (1.0f / 50.0f);
        if (D_001A539C < 0.0f)
            D_001A539C = 0.0f;
    }
    if (func_0279E0(0)) {
        D_001A53A0 += (1.0f / 50.0f);
        if (D_001A53A0 > 1.0f)
            D_001A53A0 = 1.0f;
    } else if (D_001A53A0 > 0.0f) {
        D_001A53A0 -= (1.0f / 50.0f);
        if (D_001A53A0 < 0.0f)
            D_001A53A0 = 0.0f;
    }
    if (func_0279E0(1)) {
        D_001A53A4 += (1.0f / 50.0f);
        if (D_001A53A4 > 1.0f)
            D_001A53A4 = 1.0f;
    } else if (D_001A53A4 > 0.0f) {
        D_001A53A4 -= (1.0f / 50.0f);
        if (D_001A53A4 < 0.0f)
            D_001A53A4 = 0.0f;
    }
    if (func_0279E0(2)) {
        D_001A53A8 += (1.0f / 50.0f);
        if (D_001A53A8 > 1.0f)
            D_001A53A8 = 1.0f;
    } else if (D_001A53A8 > 0.0f) {
        D_001A53A8 -= (1.0f / 50.0f);
        if (D_001A53A8 < 0.0f)
            D_001A53A8 = 0.0f;
    }
}
