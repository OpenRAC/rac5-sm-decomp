/* RAC5 role
 * Symbol: func_0AF8A8
 * Name: OpenConfirmationDialog
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Displays the requested message with the two choices from texts 0x173C and
 *   0x1649.
 * Evidence: func_0AF9B8 supplies 0x16D8 or 0x16D9. func_0C5F20 receives all three
 *   strings in mode 3.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B04E0
 */
extern int func_10F9D0(int);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);

void func_0AF8A8(int a)
{
    int first = func_10F9D0(a);
    int second = func_10F9D0(0x173c);
    int third = func_10F9D0(0x1649);
    func_0C5F20(3, (const char *)first, (const char *)second, (const char *)third);
}
