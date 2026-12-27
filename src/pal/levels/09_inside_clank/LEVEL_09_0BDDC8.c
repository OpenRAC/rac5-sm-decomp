/* RAC5 role
 * Symbol: func_0BDDC8
 * Name: OpenConfirmationDialog
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Displays the requested message with the two choices from texts 0x173C and
 *   0x1649.
 * Evidence: func_0BDED8 supplies 0x16D8 or 0x16D9. func_0D4200 receives all three
 *   strings in mode 3.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0BEA68
 */
extern int func_12B448(int);
extern void func_0D4200(int mode, const char *text, const char *first_option, const char *second_option);

void func_0BDDC8(int a)
{
    int first = func_12B448(a);
    int second = func_12B448(0x173c);
    int third = func_12B448(0x1649);
    func_0D4200(3, (const char *)first, (const char *)second, (const char *)third);
}
