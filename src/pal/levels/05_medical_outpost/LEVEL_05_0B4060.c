/* RAC5 role
 * Symbol: func_0b4060
 * Name: UpdateScopeOpacity
 * Kind: descriptive
 * Subsystem: Hud / Scope
 * Confidence: high
 * Behavior: Raises the view's scope opacity by six while the countdown stays positive
 *   after decrement. Otherwise lowers it by six, keeping it between 0 and 196.
 * Evidence: func_0B4290 uses D_001EBA58 as the alpha channel of the frame and cross.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0B4D08
 */
extern int D_001EBA50[];
extern int D_001EBA58[];

void func_0b4060(int index)
{
    int v = D_001EBA50[index];

    if (v != 0 && --D_001EBA50[index] != 0) {
        D_001EBA58[index] = D_001EBA58[index] + 6;
    } else {
        D_001EBA58[index] = D_001EBA58[index] - 6;
    }
    {
        int max = 0xc4;
        if (D_001EBA58[index] > max)
            D_001EBA58[index] = max;
    }
    if (D_001EBA58[index] < 0)
        D_001EBA58[index] = 0;
}
