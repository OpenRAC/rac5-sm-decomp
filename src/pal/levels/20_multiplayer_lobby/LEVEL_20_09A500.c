/* RAC5 role
 * Symbol: func_09A500
 * Name: OpenConfirmationDialog
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Displays the requested message with the two choices from texts 0x173C and
 *   0x1649.
 * Evidence: func_09A610 supplies 0x16D8 or 0x16D9. func_0B0B78 receives all three
 *   strings in mode 3.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x09B0C8
 */
extern int func_0E2118(int);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);

void func_09A500(int a)
{
    int first = func_0E2118(a);
    int second = func_0E2118(0x173c);
    int third = func_0E2118(0x1649);
    func_0B0B78(3, (const char *)first, (const char *)second, (const char *)third);
}
