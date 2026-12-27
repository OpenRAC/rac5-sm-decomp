/* RAC5 role
 * Symbol: func_017228
 * Name: UpdateCardPrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the stored question and both answers, save the selection and close on
 *   either answer. Dismiss a guarded prompt if the card disappears.
 * Evidence: D_00030490 gates the card check. func_0140E0 receives the three strings and
 *   func_013BF0 supplies the choice saved in D_0003048C.
 * Scope: SCES_550.19, FRONTEND.REL + 0x0183A0
 */
extern unsigned char D_00030490;
extern int D_00030480;
extern int D_00030484;
extern int D_00030488;
extern unsigned int D_0003048C;
extern int func_0207B0(int unused);
extern void func_0140E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_014118(int a0);
extern unsigned int func_013BF0(void);
extern unsigned int func_013C00(void);
extern void func_013EC0(int a0);
extern void func_0229D0(char *record);

void func_017228(char *o)
{
    unsigned int n;

    if (D_00030490 != 0) {
        if (func_0207B0(0) == 0) {
            func_013EC0(0);
            func_0229D0(o);
            return;
        }
    }
    func_0140E0(3, (const char *)D_00030480, (const char *)D_00030484, (const char *)D_00030488);
    func_014118(10);
    D_0003048C = func_013BF0();
    if (func_013C00() != 0) {
        n = func_013BF0();
        if (n != 0) {
            if (n < 3) {
                func_013EC0(0);
                func_0229D0(o);
            }
        } else {
            func_014118(4);
        }
    } else {
        func_0229D0(o);
    }
}
