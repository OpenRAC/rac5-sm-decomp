/* RAC5 role
 * Symbol: func_0b58a0
 * Name: UpdateScopeOpacity
 * Kind: descriptive
 * Subsystem: Hud / Scope
 * Confidence: high
 * Behavior: Raises the view's scope opacity by six while the countdown stays positive
 *   after decrement. Otherwise lowers it by six, keeping it between 0 and 196.
 * Evidence: func_0B5AD0 uses D_00214D58 as the alpha channel of the frame and cross.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0B6558
 */
extern int D_00214D50[];
extern int D_00214D58[];

void func_0b58a0(int index)
{
    int v = D_00214D50[index];

    if (v != 0 && --D_00214D50[index] != 0) {
        D_00214D58[index] = D_00214D58[index] + 6;
    } else {
        D_00214D58[index] = D_00214D58[index] - 6;
    }
    {
        int max = 0xc4;
        if (D_00214D58[index] > max)
            D_00214D58[index] = max;
    }
    if (D_00214D58[index] < 0)
        D_00214D58[index] = 0;
}
