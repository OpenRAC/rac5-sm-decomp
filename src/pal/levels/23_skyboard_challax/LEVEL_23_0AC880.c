/* RAC5 role
 * Symbol: func_0ac880
 * Name: UpdateScopeOpacity
 * Kind: descriptive
 * Subsystem: Hud / Scope
 * Confidence: high
 * Behavior: Raises the view's scope opacity by six while the countdown stays positive
 *   after decrement. Otherwise lowers it by six, keeping it between 0 and 196.
 * Evidence: func_0ACAB0 uses D_001CFAD8 as the alpha channel of the frame and cross.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0AD4C8
 */
extern int D_001CFAD0[];
extern int D_001CFAD8[];

void func_0ac880(int index)
{
    int v = D_001CFAD0[index];

    if (v != 0 && --D_001CFAD0[index] != 0) {
        D_001CFAD8[index] = D_001CFAD8[index] + 6;
    } else {
        D_001CFAD8[index] = D_001CFAD8[index] - 6;
    }
    {
        int max = 0xc4;
        if (D_001CFAD8[index] > max)
            D_001CFAD8[index] = max;
    }
    if (D_001CFAD8[index] < 0)
        D_001CFAD8[index] = 0;
}
