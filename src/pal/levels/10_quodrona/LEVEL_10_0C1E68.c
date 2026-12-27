/* RAC5 role
 * Symbol: func_0C1E68
 * Name: OpenConfirmationDialog
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Displays the requested message with the two choices from texts 0x173C and
 *   0x1649.
 * Evidence: func_0C1F78 supplies 0x16D8 or 0x16D9. func_0D8390 receives all three
 *   strings in mode 3.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0C2B08
 */
extern int func_130310(int);
extern void func_0D8390(int mode, const char *text, const char *first_option, const char *second_option);

void func_0C1E68(int a)
{
    int first = func_130310(a);
    int second = func_130310(0x173c);
    int third = func_130310(0x1649);
    func_0D8390(3, (const char *)first, (const char *)second, (const char *)third);
}
