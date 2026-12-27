/* RAC5 role
 * Symbol: func_0C0900
 * Name: OpenConfirmationDialog
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Displays the requested message with the two choices from texts 0x173C and
 *   0x1649.
 * Evidence: func_0C0A10 supplies 0x16D8 or 0x16D9. func_0D6D38 receives all three
 *   strings in mode 3.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C15A0
 */
extern int func_130878(int);
extern void func_0D6D38(int mode, const char *text, const char *first_option, const char *second_option);

void func_0C0900(int a)
{
    int first = func_130878(a);
    int second = func_130878(0x173c);
    int third = func_130878(0x1649);
    func_0D6D38(3, (const char *)first, (const char *)second, (const char *)third);
}
