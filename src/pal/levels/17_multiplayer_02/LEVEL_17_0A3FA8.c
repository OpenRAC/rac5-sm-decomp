/* RAC5 role
 * Symbol: func_0a3fa8
 * Name: UpdateScopeOpacity
 * Kind: descriptive
 * Subsystem: Hud / Scope
 * Confidence: high
 * Behavior: Raises the view's scope opacity by six while the countdown stays positive
 *   after decrement. Otherwise lowers it by six, keeping it between 0 and 196.
 * Evidence: func_0A41F0 uses D_0019DD58 as the alpha channel of the frame and cross.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0A4BF8
 */
extern int D_0019DD50[];
extern int D_0019DD58[];

void func_0a3fa8(int index)
{
    int v = D_0019DD50[index];

    if (v != 0 && --D_0019DD50[index] != 0) {
        D_0019DD58[index] = D_0019DD58[index] + 6;
    } else {
        D_0019DD58[index] = D_0019DD58[index] - 6;
    }
    {
        int max = 0xc4;
        if (D_0019DD58[index] > max)
            D_0019DD58[index] = max;
    }
    if (D_0019DD58[index] < 0)
        D_0019DD58[index] = 0;
}
