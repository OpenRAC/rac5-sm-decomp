/* RAC5 role
 * Symbol: func_0b7b18
 * Name: UpdateScopeOpacity
 * Kind: descriptive
 * Subsystem: Hud / Scope
 * Confidence: high
 * Behavior: Raises the view's scope opacity by six while the countdown stays positive
 *   after decrement. Otherwise lowers it by six, keeping it between 0 and 196.
 * Evidence: func_0B7D48 uses D_002109D8 as the alpha channel of the frame and cross.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0B87D0
 */
extern int D_002109D0[];
extern int D_002109D8[];

void func_0b7b18(int index)
{
    int v = D_002109D0[index];

    if (v != 0 && --D_002109D0[index] != 0) {
        D_002109D8[index] = D_002109D8[index] + 6;
    } else {
        D_002109D8[index] = D_002109D8[index] - 6;
    }
    {
        int max = 0xc4;
        if (D_002109D8[index] > max)
            D_002109D8[index] = max;
    }
    if (D_002109D8[index] < 0)
        D_002109D8[index] = 0;
}
