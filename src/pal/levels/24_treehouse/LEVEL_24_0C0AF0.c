/* RAC5 role
 * Symbol: func_0C0AF0
 * Name: UpdateCardPrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the stored question and both answers, save the selection and close on
 *   either answer. Dismiss a guarded prompt if the card disappears.
 * Evidence: D_001D1890 gates the card check. func_0D08A8 receives the three strings and
 *   func_0D03B0 supplies the choice saved in D_001D188C.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C1818
 */
extern unsigned char D_001D1890;
extern int D_001D1880;
extern int D_001D1884;
extern int D_001D1888;
extern unsigned int D_001D188C;
extern int func_1288E0(int unused);
extern void func_0D08A8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D08E0(int a0);
extern unsigned int func_0D03B0(void);
extern unsigned int func_0D03C0(void);
extern void func_0D0688(int a0);
extern void func_12B210(char *record);

void func_0C0AF0(char *o)
{
    unsigned int n;

    if (D_001D1890 != 0) {
        if (func_1288E0(0) == 0) {
            func_0D0688(0);
            func_12B210(o);
            return;
        }
    }
    func_0D08A8(3, (const char *)D_001D1880, (const char *)D_001D1884, (const char *)D_001D1888);
    func_0D08E0(10);
    D_001D188C = func_0D03B0();
    if (func_0D03C0() != 0) {
        n = func_0D03B0();
        if (n != 0) {
            if (n < 3) {
                func_0D0688(0);
                func_12B210(o);
            }
        } else {
            func_0D08E0(4);
        }
    } else {
        func_12B210(o);
    }
}
