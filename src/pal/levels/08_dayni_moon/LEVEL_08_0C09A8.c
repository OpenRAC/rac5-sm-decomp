/* RAC5 role
 * Symbol: func_0c09a8
 * Name: UpdateScopeOpacity
 * Kind: descriptive
 * Subsystem: Hud / Scope
 * Confidence: high
 * Behavior: Raises the view's scope opacity by six while the countdown stays positive
 *   after decrement. Otherwise lowers it by six, keeping it between 0 and 196.
 * Evidence: func_0C0BD8 uses D_00245598 as the alpha channel of the frame and cross.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0C1660
 */
extern int D_00245590[];
extern int D_00245598[];

void func_0c09a8(int index)
{
    int v = D_00245590[index];

    if (v != 0 && --D_00245590[index] != 0) {
        D_00245598[index] = D_00245598[index] + 6;
    } else {
        D_00245598[index] = D_00245598[index] - 6;
    }
    {
        int max = 0xc4;
        if (D_00245598[index] > max)
            D_00245598[index] = max;
    }
    if (D_00245598[index] < 0)
        D_00245598[index] = 0;
}
