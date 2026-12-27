/* RAC5 role
 * Symbol: func_0a3ac0
 * Name: UpdateScopeOpacity
 * Kind: descriptive
 * Subsystem: Hud / Scope
 * Confidence: high
 * Behavior: Raises the view's scope opacity by six while the countdown stays positive
 *   after decrement. Otherwise lowers it by six, keeping it between 0 and 196.
 * Evidence: func_0A3D08 uses D_001ABBD8 as the alpha channel of the frame and cross.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0A4710
 */
extern int D_001ABBD0[];
extern int D_001ABBD8[];

void func_0a3ac0(int index)
{
    int v = D_001ABBD0[index];

    if (v != 0 && --D_001ABBD0[index] != 0) {
        D_001ABBD8[index] = D_001ABBD8[index] + 6;
    } else {
        D_001ABBD8[index] = D_001ABBD8[index] - 6;
    }
    {
        int max = 0xc4;
        if (D_001ABBD8[index] > max)
            D_001ABBD8[index] = max;
    }
    if (D_001ABBD8[index] < 0)
        D_001ABBD8[index] = 0;
}
