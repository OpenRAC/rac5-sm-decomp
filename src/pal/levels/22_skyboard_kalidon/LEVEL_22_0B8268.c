/* RAC5 role
 * Symbol: func_0B8268
 * Name: OpenRaceDialog
 * Kind: descriptive
 * Subsystem: Skyboard / Race rules
 * Confidence: high
 * Behavior: Opens a message with one option, clears the previous answer and requests page
 *   level 8. Selects screen 0x25 unless it is already open in menu mode.
 * Evidence: func_1309C0 supplies message 0x1637 and option 0x164B. func_0B83B8 consumes
 *   the answer stored in D_001605D8.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B8F80
 */
extern int D_001605CC;
extern int D_001605D4;
extern char D_001605D8;
extern void func_0C5490(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C54C8(int a);
extern int func_016E80(int value);
extern int func_0AA1D8(void);
extern int func_0AAF30(int a0);
extern int func_0AA8A8(int a, int b);

void func_0B8268(int mode, int arg)
{
    D_001605CC = mode;
    func_0C5490(1, (const char *)mode, (const char *)arg, 0);
    D_001605D4 = 1;
    D_001605D8 = 0;
    func_0C54C8(8);
    if (func_016E80(6) != 0) {
        if ((func_0AA1D8() ^ 0x25) != 0) {
            func_0AAF30(0x25);
        }
    } else {
        func_0AA8A8(0x25, 0);
    }
}
