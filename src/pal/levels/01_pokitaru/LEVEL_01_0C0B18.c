/* RAC5 role
 * Symbol: func_0C0B18
 * Name: OpenConfirmationDialog
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Displays the requested message with the two choices from texts 0x173C and
 *   0x1649.
 * Evidence: func_0C0C28 supplies 0x16D8 or 0x16D9. func_0D6F50 receives all three
 *   strings in mode 3.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C17B8
 */
extern int func_1324B0(int);
extern void func_0D6F50(int mode, const char *text, const char *first_option, const char *second_option);

void func_0C0B18(int a)
{
    int first = func_1324B0(a);
    int second = func_1324B0(0x173c);
    int third = func_1324B0(0x1649);
    func_0D6F50(3, (const char *)first, (const char *)second, (const char *)third);
}
