/* RAC5 role
 * Symbol: func_0af348
 * Name: UpdateScopeOpacity
 * Kind: descriptive
 * Subsystem: Hud / Scope
 * Confidence: high
 * Behavior: Raises the view's scope opacity by six while the countdown stays positive
 *   after decrement. Otherwise lowers it by six, keeping it between 0 and 196.
 * Evidence: func_0AF578 uses D_001CD358 as the alpha channel of the frame and cross.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0AFFA0
 */
extern int D_001CD350[];
extern int D_001CD358[];

void func_0af348(int index)
{
    int v = D_001CD350[index];

    if (v != 0 && --D_001CD350[index] != 0) {
        D_001CD358[index] = D_001CD358[index] + 6;
    } else {
        D_001CD358[index] = D_001CD358[index] - 6;
    }
    {
        int max = 0xc4;
        if (D_001CD358[index] > max)
            D_001CD358[index] = max;
    }
    if (D_001CD358[index] < 0)
        D_001CD358[index] = 0;
}
