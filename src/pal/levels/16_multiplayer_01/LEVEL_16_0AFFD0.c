/* RAC5 role
 * Symbol: func_0AFFD0
 * Name: OpenConfirmationDialog
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Displays the requested message with the two choices from texts 0x173C and
 *   0x1649.
 * Evidence: func_0B00E0 supplies 0x16D8 or 0x16D9. func_0C6648 receives all three
 *   strings in mode 3.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B0C08
 */
extern int func_10F330(int);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);

void func_0AFFD0(int a)
{
    int first = func_10F330(a);
    int second = func_10F330(0x173c);
    int third = func_10F330(0x1649);
    func_0C6648(3, (const char *)first, (const char *)second, (const char *)third);
}
