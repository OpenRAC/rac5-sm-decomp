/* RAC5 role
 * Symbol: func_0B70C8
 * Name: ShowSaveBusyMessage
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Displays text 0x1A64 without buttons and requests page level 75 while the
 *   save operation is busy.
 * Evidence: UpdateSaveDialog refreshes it while func_10E728 reports work in progress.
 *   Both option pointers passed to func_0C5620 are null.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B7DC0
 */
extern char *func_10DFE0(int);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5658(int);

void func_0B70C8(void)
{
    const char *value = func_10DFE0(0x1a64);
    func_0C5620(0, value, 0, 0);
    func_0C5658(0x4b);
}
