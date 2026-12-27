/* RAC5 role
 * Symbol: func_0B5770
 * Name: UpdateCardPrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the stored question and both answers, save the selection and close on
 *   either answer. Dismiss a guarded prompt if the card disappears.
 * Evidence: D_001AFE08 gates the card check. func_0C5F20 receives the three strings and
 *   func_0C5A28 supplies the choice saved in D_001AFE04.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B6468
 */
extern unsigned char D_001AFE08;
extern int D_001AFDF8;
extern int D_001AFDFC;
extern int D_001AFE00;
extern unsigned int D_001AFE04;
extern int func_1102F8(int unused);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5F58(int a0);
extern unsigned int func_0C5A28(void);
extern unsigned int func_0C5A38(void);
extern void func_0C5D00(int a0);
extern void func_112480(char *record);

void func_0B5770(char *o)
{
    unsigned int n;

    if (D_001AFE08 != 0) {
        if (func_1102F8(0) == 0) {
            func_0C5D00(0);
            func_112480(o);
            return;
        }
    }
    func_0C5F20(3, (const char *)D_001AFDF8, (const char *)D_001AFDFC, (const char *)D_001AFE00);
    func_0C5F58(10);
    D_001AFE04 = func_0C5A28();
    if (func_0C5A38() != 0) {
        n = func_0C5A28();
        if (n != 0) {
            if (n < 3) {
                func_0C5D00(0);
                func_112480(o);
            }
        } else {
            func_0C5F58(4);
        }
    } else {
        func_112480(o);
    }
}
