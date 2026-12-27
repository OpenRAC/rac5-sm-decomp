/* RAC5 role
 * Symbol: func_08f140
 * Name: UpdateScopeOpacity
 * Kind: descriptive
 * Subsystem: Hud / Scope
 * Confidence: high
 * Behavior: Raises the view's scope opacity by six while the countdown stays positive
 *   after decrement. Otherwise lowers it by six, keeping it between 0 and 196.
 * Evidence: func_08F310 uses D_0010CE38 as the alpha channel of the frame and cross.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x08FD20
 */
extern int D_0010CE30[];
extern int D_0010CE38[];

void func_08f140(int index)
{
    int v = D_0010CE30[index];

    if (v != 0 && --D_0010CE30[index] != 0) {
        D_0010CE38[index] = D_0010CE38[index] + 6;
    } else {
        D_0010CE38[index] = D_0010CE38[index] - 6;
    }
    {
        int max = 0xc4;
        if (D_0010CE38[index] > max)
            D_0010CE38[index] = max;
    }
    if (D_0010CE38[index] < 0)
        D_0010CE38[index] = 0;
}
