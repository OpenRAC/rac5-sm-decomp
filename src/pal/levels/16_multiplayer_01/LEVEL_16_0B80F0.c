/* RAC5 role
 * Symbol: func_0B80F0
 * Name: ShowSaveBusyMessage
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Displays text 0x1A64 without buttons and requests page level 75 while the
 *   save operation is busy.
 * Evidence: UpdateSaveDialog refreshes it while func_10FA78 reports work in progress.
 *   Both option pointers passed to func_0C6648 are null.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B8DE8
 */
extern char *func_10F330(int);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C6680(int);

void func_0B80F0(void)
{
    const char *value = func_10F330(0x1a64);
    func_0C6648(0, value, 0, 0);
    func_0C6680(0x4b);
}
