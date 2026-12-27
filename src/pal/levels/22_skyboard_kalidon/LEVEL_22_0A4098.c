/* RAC5 role
 * Symbol: func_0a4098
 * Name: UpdateScopeOpacity
 * Kind: descriptive
 * Subsystem: Hud / Scope
 * Confidence: high
 * Behavior: Raises the view's scope opacity by six while the countdown stays positive
 *   after decrement. Otherwise lowers it by six, keeping it between 0 and 196.
 * Evidence: func_0A4238 uses D_0015BA58 as the alpha channel of the frame and cross.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0A4CE0
 */
extern int D_0015BA50[];
extern int D_0015BA58[];

void func_0a4098(int index)
{
    int v = D_0015BA50[index];

    if (v != 0 && --D_0015BA50[index] != 0) {
        D_0015BA58[index] = D_0015BA58[index] + 6;
    } else {
        D_0015BA58[index] = D_0015BA58[index] - 6;
    }
    {
        int max = 0xc4;
        if (D_0015BA58[index] > max)
            D_0015BA58[index] = max;
    }
    if (D_0015BA58[index] < 0)
        D_0015BA58[index] = 0;
}
