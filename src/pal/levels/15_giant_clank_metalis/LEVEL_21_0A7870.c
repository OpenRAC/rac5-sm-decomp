/* RAC5 role
 * Symbol: func_0A7870
 * Name: UpdateCardPrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the stored question and both answers, save the selection and close on
 *   either answer. Dismiss a guarded prompt if the card disappears.
 * Evidence: D_00155890 gates the card check. func_0B7590 receives the three strings and
 *   func_0B7098 supplies the choice saved in D_0015588C.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0A8548
 */
extern unsigned char D_00155890;
extern int D_00155880;
extern int D_00155884;
extern int D_00155888;
extern unsigned int D_0015588C;
extern int func_0F1CA8(int unused);
extern void func_0B7590(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B75C8(int a0);
extern unsigned int func_0B7098(void);
extern unsigned int func_0B70A8(void);
extern void func_0B7370(int a0);
extern void func_0F45D8(char *record);

void func_0A7870(char *o)
{
    unsigned int n;

    if (D_00155890 != 0) {
        if (func_0F1CA8(0) == 0) {
            func_0B7370(0);
            func_0F45D8(o);
            return;
        }
    }
    func_0B7590(3, (const char *)D_00155880, (const char *)D_00155884, (const char *)D_00155888);
    func_0B75C8(10);
    D_0015588C = func_0B7098();
    if (func_0B70A8() != 0) {
        n = func_0B7098();
        if (n != 0) {
            if (n < 3) {
                func_0B7370(0);
                func_0F45D8(o);
            }
        } else {
            func_0B75C8(4);
        }
    } else {
        func_0F45D8(o);
    }
}
