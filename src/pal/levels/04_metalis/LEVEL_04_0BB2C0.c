/* RAC5 role
 * Symbol: func_0bb2c0
 * Name: UpdateScopeOpacity
 * Kind: descriptive
 * Subsystem: Hud / Scope
 * Confidence: high
 * Behavior: Raises the view's scope opacity by six while the countdown stays positive
 *   after decrement. Otherwise lowers it by six, keeping it between 0 and 196.
 * Evidence: func_0BB4F0 uses D_00215B98 as the alpha channel of the frame and cross.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0BBF78
 */
extern int D_00215B90[];
extern int D_00215B98[];

void func_0bb2c0(int index)
{
    int v = D_00215B90[index];

    if (v != 0 && --D_00215B90[index] != 0) {
        D_00215B98[index] = D_00215B98[index] + 6;
    } else {
        D_00215B98[index] = D_00215B98[index] - 6;
    }
    {
        int max = 0xc4;
        if (D_00215B98[index] > max)
            D_00215B98[index] = max;
    }
    if (D_00215B98[index] < 0)
        D_00215B98[index] = 0;
}
