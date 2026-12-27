/* RAC5 role
 * Symbol: func_0A03C8
 * Name: UpdateCardPrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the stored question and both answers, save the selection and close on
 *   either answer. Dismiss a guarded prompt if the card disappears.
 * Evidence: D_00111368 gates the card check. func_0B0B78 receives the three strings and
 *   func_0B0680 supplies the choice saved in D_00111364.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A1050
 */
extern unsigned char D_00111368;
extern int D_00111358;
extern int D_0011135C;
extern int D_00111360;
extern unsigned int D_00111364;
extern int func_0E2A40(int unused);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B0BB0(int a0);
extern unsigned int func_0B0680(void);
extern unsigned int func_0B0690(void);
extern void func_0B0958(int a0);
extern void func_0E4BC8(char *record);

void func_0A03C8(char *o)
{
    unsigned int n;

    if (D_00111368 != 0) {
        if (func_0E2A40(0) == 0) {
            func_0B0958(0);
            func_0E4BC8(o);
            return;
        }
    }
    func_0B0B78(3, (const char *)D_00111358, (const char *)D_0011135C, (const char *)D_00111360);
    func_0B0BB0(10);
    D_00111364 = func_0B0680();
    if (func_0B0690() != 0) {
        n = func_0B0680();
        if (n != 0) {
            if (n < 3) {
                func_0B0958(0);
                func_0E4BC8(o);
            }
        } else {
            func_0B0BB0(4);
        }
    } else {
        func_0E4BC8(o);
    }
}
