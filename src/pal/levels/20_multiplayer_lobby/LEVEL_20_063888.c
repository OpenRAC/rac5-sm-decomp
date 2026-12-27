/* RAC5 role
 * Symbol: func_063888
 * Name: UpdateOptionFades
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Move four blend factors toward one for enabled options and zero for disabled
 *   options in steps of 1/50.
 * Evidence: UpdateObjectPools runs this step. func_024940 checks options 3, 0, 1 and 2 in
 *   that order. The visual effect of each factor is unclear.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x063978
 */
extern float D_001068FC;
extern float D_00106900;
extern float D_00106904;
extern float D_00106908;
extern int func_024940(int i);

void func_063888(void)
{
    if (func_024940(3)) {
        D_001068FC += (1.0f / 50.0f);
        if (D_001068FC > 1.0f)
            D_001068FC = 1.0f;
    } else if (D_001068FC > 0.0f) {
        D_001068FC -= (1.0f / 50.0f);
        if (D_001068FC < 0.0f)
            D_001068FC = 0.0f;
    }
    if (func_024940(0)) {
        D_00106900 += (1.0f / 50.0f);
        if (D_00106900 > 1.0f)
            D_00106900 = 1.0f;
    } else if (D_00106900 > 0.0f) {
        D_00106900 -= (1.0f / 50.0f);
        if (D_00106900 < 0.0f)
            D_00106900 = 0.0f;
    }
    if (func_024940(1)) {
        D_00106904 += (1.0f / 50.0f);
        if (D_00106904 > 1.0f)
            D_00106904 = 1.0f;
    } else if (D_00106904 > 0.0f) {
        D_00106904 -= (1.0f / 50.0f);
        if (D_00106904 < 0.0f)
            D_00106904 = 0.0f;
    }
    if (func_024940(2)) {
        D_00106908 += (1.0f / 50.0f);
        if (D_00106908 > 1.0f)
            D_00106908 = 1.0f;
    } else if (D_00106908 > 0.0f) {
        D_00106908 -= (1.0f / 50.0f);
        if (D_00106908 < 0.0f)
            D_00106908 = 0.0f;
    }
}
