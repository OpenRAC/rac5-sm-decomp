/* RAC5 role
 * Symbol: func_0CBA40
 * Name: OpenConfirmationDialog
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Displays the requested message with the two choices from texts 0x173C and
 *   0x1649.
 * Evidence: func_0CBB50 supplies 0x16D8 or 0x16D9. func_0E1F10 receives all three
 *   strings in mode 3.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0CC6E0
 */
extern int func_1439E8(int);
extern void func_0E1F10(int mode, const char *text, const char *first_option, const char *second_option);

void func_0CBA40(int a)
{
    int first = func_1439E8(a);
    int second = func_1439E8(0x173c);
    int third = func_1439E8(0x1649);
    func_0E1F10(3, (const char *)first, (const char *)second, (const char *)third);
}
