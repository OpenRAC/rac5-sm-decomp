/* RAC5 role
 * Symbol: func_090488
 * Name: StartPairedHudTimers
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: medium
 * Behavior: Requests a duration of 75 for both players in each of two display tables.
 * Evidence: func_090870 and func_090748 each check a busy flag before setting state 2 and
 *   scaling the duration. UpdateQuickSelectInput calls this when closing the ring.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x091068
 */
extern void func_090870(unsigned int channel, int value);
extern void func_090748(unsigned int channel, int value);

void func_090488(void)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        func_090870(i, 0x4B);
        func_090748(i, 0x4B);
    }
}
