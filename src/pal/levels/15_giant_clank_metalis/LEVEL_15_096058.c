/* RAC5 role
 * Symbol: func_096058
 * Name: UpdateScopeOpacity
 * Kind: descriptive
 * Subsystem: Hud / Scope
 * Confidence: high
 * Behavior: Raises the view's scope opacity by six while the countdown stays positive
 *   after decrement. Otherwise lowers it by six, keeping it between 0 and 196.
 * Evidence: func_0961F8 uses D_00151358 as the alpha channel of the frame and cross.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x096C60
 */
extern int D_00151350[];
extern int D_00151358[];

void func_096058(int index)
{
    int v = D_00151350[index];

    if (v != 0 && --D_00151350[index] != 0) {
        D_00151358[index] = D_00151358[index] + 6;
    } else {
        D_00151358[index] = D_00151358[index] - 6;
    }
    {
        int max = 0xc4;
        if (D_00151358[index] > max)
            D_00151358[index] = max;
    }
    if (D_00151358[index] < 0)
        D_00151358[index] = 0;
}
