/* RAC5 role
 * Symbol: func_0AF510
 * Name: OpenConfirmationDialog
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Displays the requested message with the two choices from texts 0x173C and
 *   0x1649.
 * Evidence: func_0AF620 supplies 0x16D8 or 0x16D9. func_0C5B88 receives all three
 *   strings in mode 3.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B0148
 */
extern int func_10E8A8(int);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);

void func_0AF510(int a)
{
    int first = func_10E8A8(a);
    int second = func_10E8A8(0x173c);
    int third = func_10E8A8(0x1649);
    func_0C5B88(3, (const char *)first, (const char *)second, (const char *)third);
}
