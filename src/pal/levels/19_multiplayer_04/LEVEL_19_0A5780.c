/* RAC5 role
 * Symbol: func_0A5780
 * Name: StartPairedHudTimers
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: medium
 * Behavior: Requests a duration of 75 for both players in each of two display tables.
 * Evidence: func_0A5B88 and func_0A5A40 each check a busy flag before setting state 2 and
 *   scaling the duration. UpdateQuickSelectInput calls this when closing the ring.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0A63D0
 */
extern void func_0A5B88(unsigned int channel, int value);
extern void func_0A5A40(unsigned int channel, int value);

void func_0A5780(void)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        func_0A5B88(i, 0x4B);
        func_0A5A40(i, 0x4B);
    }
}
