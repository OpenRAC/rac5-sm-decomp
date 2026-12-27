/* RAC5 role
 * Symbol: func_0BA3E0
 * Name: OpenConfirmationDialog
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Displays the requested message with the two choices from texts 0x173C and
 *   0x1649.
 * Evidence: func_0BA4F0 supplies 0x16D8 or 0x16D9. func_0D08A8 receives all three
 *   strings in mode 3.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0BB020
 */
extern int func_127FB0(int);
extern void func_0D08A8(int mode, const char *text, const char *first_option, const char *second_option);

void func_0BA3E0(int a)
{
    int first = func_127FB0(a);
    int second = func_127FB0(0x173c);
    int third = func_127FB0(0x1649);
    func_0D08A8(3, (const char *)first, (const char *)second, (const char *)third);
}
