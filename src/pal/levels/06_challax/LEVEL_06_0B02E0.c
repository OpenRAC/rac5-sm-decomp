/* RAC5 role
 * Symbol: func_0b02e0
 * Name: UpdateScopeOpacity
 * Kind: descriptive
 * Subsystem: Hud / Scope
 * Confidence: high
 * Behavior: Raises the view's scope opacity by six while the countdown stays positive
 *   after decrement. Otherwise lowers it by six, keeping it between 0 and 196.
 * Evidence: func_0B0510 uses D_001EB5D8 as the alpha channel of the frame and cross.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0B0F88
 */
extern int D_001EB5D0[];
extern int D_001EB5D8[];

void func_0b02e0(int index)
{
    int v = D_001EB5D0[index];

    if (v != 0 && --D_001EB5D0[index] != 0) {
        D_001EB5D8[index] = D_001EB5D8[index] + 6;
    } else {
        D_001EB5D8[index] = D_001EB5D8[index] - 6;
    }
    {
        int max = 0xc4;
        if (D_001EB5D8[index] > max)
            D_001EB5D8[index] = max;
    }
    if (D_001EB5D8[index] < 0)
        D_001EB5D8[index] = 0;
}
