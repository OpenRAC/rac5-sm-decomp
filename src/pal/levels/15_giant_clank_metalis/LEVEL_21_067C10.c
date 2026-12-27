/* RAC5 role
 * Symbol: func_067C10
 * Name: UpdateOptionFades
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Move four blend factors toward one for enabled options and zero for disabled
 *   options in steps of 1/50.
 * Evidence: UpdateObjectPools runs this step. func_023BC8 checks options 3, 0, 1 and 2 in
 *   that order. The visual effect of each factor is unclear.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x067D28
 */
extern float D_0014AE6C;
extern float D_0014AE70;
extern float D_0014AE74;
extern float D_0014AE78;
extern int func_023BC8(int i);

void func_067C10(void)
{
    if (func_023BC8(3)) {
        D_0014AE6C += (1.0f / 50.0f);
        if (D_0014AE6C > 1.0f)
            D_0014AE6C = 1.0f;
    } else if (D_0014AE6C > 0.0f) {
        D_0014AE6C -= (1.0f / 50.0f);
        if (D_0014AE6C < 0.0f)
            D_0014AE6C = 0.0f;
    }
    if (func_023BC8(0)) {
        D_0014AE70 += (1.0f / 50.0f);
        if (D_0014AE70 > 1.0f)
            D_0014AE70 = 1.0f;
    } else if (D_0014AE70 > 0.0f) {
        D_0014AE70 -= (1.0f / 50.0f);
        if (D_0014AE70 < 0.0f)
            D_0014AE70 = 0.0f;
    }
    if (func_023BC8(1)) {
        D_0014AE74 += (1.0f / 50.0f);
        if (D_0014AE74 > 1.0f)
            D_0014AE74 = 1.0f;
    } else if (D_0014AE74 > 0.0f) {
        D_0014AE74 -= (1.0f / 50.0f);
        if (D_0014AE74 < 0.0f)
            D_0014AE74 = 0.0f;
    }
    if (func_023BC8(2)) {
        D_0014AE78 += (1.0f / 50.0f);
        if (D_0014AE78 > 1.0f)
            D_0014AE78 = 1.0f;
    } else if (D_0014AE78 > 0.0f) {
        D_0014AE78 -= (1.0f / 50.0f);
        if (D_0014AE78 < 0.0f)
            D_0014AE78 = 0.0f;
    }
}
