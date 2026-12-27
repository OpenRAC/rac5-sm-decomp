/* RAC5 role
 * Symbol: func_0748F0
 * Name: UpdateOptionFades
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Move four blend factors toward one for enabled options and zero for disabled
 *   options in steps of 1/50.
 * Evidence: UpdateObjectPools runs this step. func_024988 checks options 3, 0, 1 and 2 in
 *   that order. The visual effect of each factor is unclear.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x074A30
 */
extern float D_0015556C;
extern float D_00155570;
extern float D_00155574;
extern float D_00155578;
extern int func_024988(int i);

void func_0748F0(void)
{
    if (func_024988(3)) {
        D_0015556C += (1.0f / 50.0f);
        if (D_0015556C > 1.0f)
            D_0015556C = 1.0f;
    } else if (D_0015556C > 0.0f) {
        D_0015556C -= (1.0f / 50.0f);
        if (D_0015556C < 0.0f)
            D_0015556C = 0.0f;
    }
    if (func_024988(0)) {
        D_00155570 += (1.0f / 50.0f);
        if (D_00155570 > 1.0f)
            D_00155570 = 1.0f;
    } else if (D_00155570 > 0.0f) {
        D_00155570 -= (1.0f / 50.0f);
        if (D_00155570 < 0.0f)
            D_00155570 = 0.0f;
    }
    if (func_024988(1)) {
        D_00155574 += (1.0f / 50.0f);
        if (D_00155574 > 1.0f)
            D_00155574 = 1.0f;
    } else if (D_00155574 > 0.0f) {
        D_00155574 -= (1.0f / 50.0f);
        if (D_00155574 < 0.0f)
            D_00155574 = 0.0f;
    }
    if (func_024988(2)) {
        D_00155578 += (1.0f / 50.0f);
        if (D_00155578 > 1.0f)
            D_00155578 = 1.0f;
    } else if (D_00155578 > 0.0f) {
        D_00155578 -= (1.0f / 50.0f);
        if (D_00155578 < 0.0f)
            D_00155578 = 0.0f;
    }
}
