/* RAC5 role
 * Symbol: func_0A4E80
 * Name: StartPairedHudTimers
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: medium
 * Behavior: Requests a duration of 75 for both players in each of two display tables.
 * Evidence: func_0A5288 and func_0A5140 each check a busy flag before setting state 2 and
 *   scaling the duration. UpdateQuickSelectInput calls this when closing the ring.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0A5AD0
 */
extern void func_0A5288(unsigned int channel, int value);
extern void func_0A5140(unsigned int channel, int value);

void func_0A4E80(void)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        func_0A5288(i, 0x4B);
        func_0A5140(i, 0x4B);
    }
}
