/* RAC5 role
 * Symbol: func_0C0B58
 * Name: OpenRaceDialog
 * Kind: descriptive
 * Subsystem: Skyboard / Race rules
 * Confidence: high
 * Behavior: Opens a message with one option, clears the previous answer and requests page
 *   level 8. Selects screen 0x25 unless it is already open in menu mode.
 * Evidence: func_17D6A0 supplies message 0x1637 and option 0x164B. func_0C0CA8 consumes
 *   the answer stored in D_001D4658.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0C1870
 */
extern int D_001D464C;
extern int D_001D4654;
extern char D_001D4658;
extern void func_0CDD80(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0CDDB8(int a);
extern int func_019378(int value);
extern int func_0B2AC8(void);
extern int func_0B3820(int a0);
extern int func_0B3198(int a, int b);

void func_0C0B58(int mode, int arg)
{
    D_001D464C = mode;
    func_0CDD80(1, (const char *)mode, (const char *)arg, 0);
    D_001D4654 = 1;
    D_001D4658 = 0;
    func_0CDDB8(8);
    if (func_019378(6) != 0) {
        if ((func_0B2AC8() ^ 0x25) != 0) {
            func_0B3820(0x25);
        }
    } else {
        func_0B3198(0x25, 0);
    }
}
