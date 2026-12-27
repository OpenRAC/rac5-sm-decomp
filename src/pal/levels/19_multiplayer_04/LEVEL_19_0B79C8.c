/* RAC5 role
 * Symbol: func_0B79C8
 * Name: ShowSaveBusyMessage
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Displays text 0x1A64 without buttons and requests page level 75 while the
 *   save operation is busy.
 * Evidence: UpdateSaveDialog refreshes it while func_110118 reports work in progress.
 *   Both option pointers passed to func_0C5F20 are null.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B86C0
 */
extern char *func_10F9D0(int);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5F58(int);

void func_0B79C8(void)
{
    const char *value = func_10F9D0(0x1a64);
    func_0C5F20(0, value, 0, 0);
    func_0C5F58(0x4b);
}
