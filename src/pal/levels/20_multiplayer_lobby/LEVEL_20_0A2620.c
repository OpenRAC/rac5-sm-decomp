/* RAC5 role
 * Symbol: func_0A2620
 * Name: ShowSaveBusyMessage
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Displays text 0x1A64 without buttons and requests page level 75 while the
 *   save operation is busy.
 * Evidence: UpdateSaveDialog refreshes it while func_0E2860 reports work in progress.
 *   Both option pointers passed to func_0B0B78 are null.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A32A8
 */
extern char *func_0E2118(int);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B0BB0(int);

void func_0A2620(void)
{
    const char *value = func_0E2118(0x1a64);
    func_0B0B78(0, value, 0, 0);
    func_0B0BB0(0x4b);
}
