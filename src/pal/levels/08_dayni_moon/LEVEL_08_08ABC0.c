/* RAC5 role
 * Symbol: func_08ABC0
 * Name: UpdateOptionFades
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: medium
 * Behavior: Move four blend factors toward one for enabled options and zero for disabled
 *   options in steps of 1/50.
 * Evidence: UpdateObjectPools runs this step. func_02A968 checks options 3, 0, 1 and 2 in
 *   that order. The visual effect of each factor is unclear.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x08AD70
 */
extern float D_0023F0AC;
extern float D_0023F0B0;
extern float D_0023F0B4;
extern float D_0023F0B8;
extern int func_02A968(int i);

void func_08ABC0(void)
{
    if (func_02A968(3)) {
        D_0023F0AC += (1.0f / 50.0f);
        if (D_0023F0AC > 1.0f)
            D_0023F0AC = 1.0f;
    } else if (D_0023F0AC > 0.0f) {
        D_0023F0AC -= (1.0f / 50.0f);
        if (D_0023F0AC < 0.0f)
            D_0023F0AC = 0.0f;
    }
    if (func_02A968(0)) {
        D_0023F0B0 += (1.0f / 50.0f);
        if (D_0023F0B0 > 1.0f)
            D_0023F0B0 = 1.0f;
    } else if (D_0023F0B0 > 0.0f) {
        D_0023F0B0 -= (1.0f / 50.0f);
        if (D_0023F0B0 < 0.0f)
            D_0023F0B0 = 0.0f;
    }
    if (func_02A968(1)) {
        D_0023F0B4 += (1.0f / 50.0f);
        if (D_0023F0B4 > 1.0f)
            D_0023F0B4 = 1.0f;
    } else if (D_0023F0B4 > 0.0f) {
        D_0023F0B4 -= (1.0f / 50.0f);
        if (D_0023F0B4 < 0.0f)
            D_0023F0B4 = 0.0f;
    }
    if (func_02A968(2)) {
        D_0023F0B8 += (1.0f / 50.0f);
        if (D_0023F0B8 > 1.0f)
            D_0023F0B8 = 1.0f;
    } else if (D_0023F0B8 > 0.0f) {
        D_0023F0B8 -= (1.0f / 50.0f);
        if (D_0023F0B8 < 0.0f)
            D_0023F0B8 = 0.0f;
    }
}
