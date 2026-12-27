/* RAC5 role
 * Symbol: func_0BB418
 * Name: OpenConfirmationDialog
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Displays the requested message with the two choices from texts 0x173C and
 *   0x1649.
 * Evidence: func_0BB528 supplies 0x16D8 or 0x16D9. func_0D1850 receives all three
 *   strings in mode 3.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0BC0A8
 */
extern int func_128B80(int);
extern void func_0D1850(int mode, const char *text, const char *first_option, const char *second_option);

void func_0BB418(int a)
{
    int first = func_128B80(a);
    int second = func_128B80(0x173c);
    int third = func_128B80(0x1649);
    func_0D1850(3, (const char *)first, (const char *)second, (const char *)third);
}
