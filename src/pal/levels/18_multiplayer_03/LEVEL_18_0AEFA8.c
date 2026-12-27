/* RAC5 role
 * Symbol: func_0AEFA8
 * Name: OpenConfirmationDialog
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Displays the requested message with the two choices from texts 0x173C and
 *   0x1649.
 * Evidence: func_0AF0B8 supplies 0x16D8 or 0x16D9. func_0C5620 receives all three
 *   strings in mode 3.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0AFBE0
 */
extern int func_10DFE0(int);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);

void func_0AEFA8(int a)
{
    int first = func_10DFE0(a);
    int second = func_10DFE0(0x173c);
    int third = func_10DFE0(0x1649);
    func_0C5620(3, (const char *)first, (const char *)second, (const char *)third);
}
