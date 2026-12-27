/* RAC5 role
 * Symbol: func_0bc3c8
 * Name: UpdateScopeOpacity
 * Kind: descriptive
 * Subsystem: Hud / Scope
 * Confidence: high
 * Behavior: Raises the view's scope opacity by six while the countdown stays positive
 *   after decrement. Otherwise lowers it by six, keeping it between 0 and 196.
 * Evidence: func_0BC5F8 uses D_00211698 as the alpha channel of the frame and cross.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0BD080
 */
extern int D_00211690[];
extern int D_00211698[];

void func_0bc3c8(int index)
{
    int v = D_00211690[index];

    if (v != 0 && --D_00211690[index] != 0) {
        D_00211698[index] = D_00211698[index] + 6;
    } else {
        D_00211698[index] = D_00211698[index] - 6;
    }
    {
        int max = 0xc4;
        if (D_00211698[index] > max)
            D_00211698[index] = max;
    }
    if (D_00211698[index] < 0)
        D_00211698[index] = 0;
}
