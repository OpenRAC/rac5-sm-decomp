/* RAC5 role
 * Symbol: func_0B7630
 * Name: ShowSaveBusyMessage
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Displays text 0x1A64 without buttons and requests page level 75 while the
 *   save operation is busy.
 * Evidence: UpdateSaveDialog refreshes it while func_10EFF0 reports work in progress.
 *   Both option pointers passed to func_0C5B88 are null.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B8328
 */
extern char *func_10E8A8(int);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5BC0(int);

void func_0B7630(void)
{
    const char *value = func_10E8A8(0x1a64);
    func_0C5B88(0, value, 0, 0);
    func_0C5BC0(0x4b);
}
