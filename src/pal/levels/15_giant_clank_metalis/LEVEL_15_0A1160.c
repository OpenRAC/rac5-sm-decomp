/* RAC5 role
 * Symbol: func_0A1160
 * Name: OpenConfirmationDialog
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Displays the requested message with the two choices from texts 0x173C and
 *   0x1649.
 * Evidence: func_0A1270 supplies 0x16D8 or 0x16D9. func_0B7590 receives all three
 *   strings in mode 3.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0A1D50
 */
extern int func_0F1378(int);
extern void func_0B7590(int mode, const char *text, const char *first_option, const char *second_option);

void func_0A1160(int a)
{
    int first = func_0F1378(a);
    int second = func_0F1378(0x173c);
    int third = func_0F1378(0x1649);
    func_0B7590(3, (const char *)first, (const char *)second, (const char *)third);
}
