/* RAC5 role
 * Symbol: func_0C7428
 * Name: OpenConfirmationDialog
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Displays the requested message with the two choices from texts 0x173C and
 *   0x1649.
 * Evidence: func_0C7538 supplies 0x16D8 or 0x16D9. func_0DD8E0 receives all three
 *   strings in mode 3.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0C80C8
 */
extern int func_138860(int);
extern void func_0DD8E0(int mode, const char *text, const char *first_option, const char *second_option);

void func_0C7428(int a)
{
    int first = func_138860(a);
    int second = func_138860(0x173c);
    int third = func_138860(0x1649);
    func_0DD8E0(3, (const char *)first, (const char *)second, (const char *)third);
}
