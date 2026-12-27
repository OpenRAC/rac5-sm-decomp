/* RAC5 role
 * Symbol: func_0B56D8
 * Name: UpdateCardPrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the stored question and both answers, save the selection and close on
 *   either answer. Dismiss a guarded prompt if the card disappears.
 * Evidence: D_0015FF90 gates the card check. func_0C5490 receives the three strings and
 *   func_0C4F98 supplies the choice saved in D_0015FF8C.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B63F0
 */
extern unsigned char D_0015FF90;
extern int D_0015FF80;
extern int D_0015FF84;
extern int D_0015FF88;
extern unsigned int D_0015FF8C;
extern int func_10A2B0(int unused);
extern void func_0C5490(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C54C8(int a0);
extern unsigned int func_0C4F98(void);
extern unsigned int func_0C4FA8(void);
extern void func_0C5270(int a0);
extern void func_10CBE0(char *record);

void func_0B56D8(char *o)
{
    unsigned int n;

    if (D_0015FF90 != 0) {
        if (func_10A2B0(0) == 0) {
            func_0C5270(0);
            func_10CBE0(o);
            return;
        }
    }
    func_0C5490(3, (const char *)D_0015FF80, (const char *)D_0015FF84, (const char *)D_0015FF88);
    func_0C54C8(10);
    D_0015FF8C = func_0C4F98();
    if (func_0C4FA8() != 0) {
        n = func_0C4F98();
        if (n != 0) {
            if (n < 3) {
                func_0C5270(0);
                func_10CBE0(o);
            }
        } else {
            func_0C54C8(4);
        }
    } else {
        func_10CBE0(o);
    }
}
