/* RAC5 role
 * Symbol: func_0CCA40
 * Name: UpdateCardPrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the stored question and both answers, save the selection and close on
 *   either answer. Dismiss a guarded prompt if the card disappears.
 * Evidence: D_0021A0D0 gates the card check. func_0DC800 receives the three strings and
 *   func_0DC308 supplies the choice saved in D_0021A0CC.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CD7C8
 */
extern unsigned char D_0021A0D0;
extern int D_0021A0C0;
extern int D_0021A0C4;
extern int D_0021A0C8;
extern unsigned int D_0021A0CC;
extern int func_13F260(int unused);
extern void func_0DC800(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DC838(int a0);
extern unsigned int func_0DC308(void);
extern unsigned int func_0DC318(void);
extern void func_0DC5E0(int a0);
extern void func_141B90(char *record);

void func_0CCA40(char *o)
{
    unsigned int n;

    if (D_0021A0D0 != 0) {
        if (func_13F260(0) == 0) {
            func_0DC5E0(0);
            func_141B90(o);
            return;
        }
    }
    func_0DC800(3, (const char *)D_0021A0C0, (const char *)D_0021A0C4, (const char *)D_0021A0C8);
    func_0DC838(10);
    D_0021A0CC = func_0DC308();
    if (func_0DC318() != 0) {
        n = func_0DC308();
        if (n != 0) {
            if (n < 3) {
                func_0DC5E0(0);
                func_141B90(o);
            }
        } else {
            func_0DC838(4);
        }
    } else {
        func_141B90(o);
    }
}
