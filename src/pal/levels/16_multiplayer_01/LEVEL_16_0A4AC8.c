/* RAC5 role
 * Symbol: func_0a4ac8
 * Name: UpdateScopeOpacity
 * Kind: descriptive
 * Subsystem: Hud / Scope
 * Confidence: high
 * Behavior: Raises the view's scope opacity by six while the countdown stays positive
 *   after decrement. Otherwise lowers it by six, keeping it between 0 and 196.
 * Evidence: func_0A4D10 uses D_001AA758 as the alpha channel of the frame and cross.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0A5718
 */
extern int D_001AA750[];
extern int D_001AA758[];

void func_0a4ac8(int index)
{
    int v = D_001AA750[index];

    if (v != 0 && --D_001AA750[index] != 0) {
        D_001AA758[index] = D_001AA758[index] + 6;
    } else {
        D_001AA758[index] = D_001AA758[index] - 6;
    }
    {
        int max = 0xc4;
        if (D_001AA758[index] > max)
            D_001AA758[index] = max;
    }
    if (D_001AA758[index] < 0)
        D_001AA758[index] = 0;
}
