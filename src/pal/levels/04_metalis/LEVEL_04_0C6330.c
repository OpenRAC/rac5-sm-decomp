/* RAC5 role
 * Symbol: func_0C6330
 * Name: OpenConfirmationDialog
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Displays the requested message with the two choices from texts 0x173C and
 *   0x1649.
 * Evidence: func_0C6440 supplies 0x16D8 or 0x16D9. func_0DC800 receives all three
 *   strings in mode 3.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0C6FD0
 */
extern int func_13E930(int);
extern void func_0DC800(int mode, const char *text, const char *first_option, const char *second_option);

void func_0C6330(int a)
{
    int first = func_13E930(a);
    int second = func_13E930(0x173c);
    int third = func_13E930(0x1649);
    func_0DC800(3, (const char *)first, (const char *)second, (const char *)third);
}
