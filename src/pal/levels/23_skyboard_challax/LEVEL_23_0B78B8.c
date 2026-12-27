/* RAC5 role
 * Symbol: func_0B78B8
 * Name: OpenConfirmationDialog
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Displays the requested message with the two choices from texts 0x173C and
 *   0x1649.
 * Evidence: func_0B79C8 supplies 0x16D8 or 0x16D9. func_0CDD80 receives all three
 *   strings in mode 3.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0B84E8
 */
extern int func_123C28(int);
extern void func_0CDD80(int mode, const char *text, const char *first_option, const char *second_option);

void func_0B78B8(int a)
{
    int first = func_123C28(a);
    int second = func_123C28(0x173c);
    int third = func_123C28(0x1649);
    func_0CDD80(3, (const char *)first, (const char *)second, (const char *)third);
}
