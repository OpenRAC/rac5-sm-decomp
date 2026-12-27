/* RAC5 role
 * Symbol: func_0AEFC8
 * Name: OpenConfirmationDialog
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Displays the requested message with the two choices from texts 0x173C and
 *   0x1649.
 * Evidence: func_0AF0D8 supplies 0x16D8 or 0x16D9. func_0C5490 receives all three
 *   strings in mode 3.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0AFBF8
 */
extern int func_109980(int);
extern void func_0C5490(int mode, const char *text, const char *first_option, const char *second_option);

void func_0AEFC8(int a)
{
    int first = func_109980(a);
    int second = func_109980(0x173c);
    int third = func_109980(0x1649);
    func_0C5490(3, (const char *)first, (const char *)second, (const char *)third);
}
