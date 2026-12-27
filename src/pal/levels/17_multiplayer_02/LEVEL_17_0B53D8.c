/* RAC5 role
 * Symbol: func_0B53D8
 * Name: UpdateCardPrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the stored question and both answers, save the selection and close on
 *   either answer. Dismiss a guarded prompt if the card disappears.
 * Evidence: D_001A2288 gates the card check. func_0C5B88 receives the three strings and
 *   func_0C5690 supplies the choice saved in D_001A2284.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B60D0
 */
extern unsigned char D_001A2288;
extern int D_001A2278;
extern int D_001A227C;
extern int D_001A2280;
extern unsigned int D_001A2284;
extern int func_10F1D0(int unused);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5BC0(int a0);
extern unsigned int func_0C5690(void);
extern unsigned int func_0C56A0(void);
extern void func_0C5968(int a0);
extern void func_111358(char *record);

void func_0B53D8(char *o)
{
    unsigned int n;

    if (D_001A2288 != 0) {
        if (func_10F1D0(0) == 0) {
            func_0C5968(0);
            func_111358(o);
            return;
        }
    }
    func_0C5B88(3, (const char *)D_001A2278, (const char *)D_001A227C, (const char *)D_001A2280);
    func_0C5BC0(10);
    D_001A2284 = func_0C5690();
    if (func_0C56A0() != 0) {
        n = func_0C5690();
        if (n != 0) {
            if (n < 3) {
                func_0C5968(0);
                func_111358(o);
            }
        } else {
            func_0C5BC0(4);
        }
    } else {
        func_111358(o);
    }
}
