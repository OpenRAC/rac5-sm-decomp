/* RAC5 role
 * Symbol: func_0C8668
 * Name: UpdateCardPrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the stored question and both answers, save the selection and close on
 *   either answer. Dismiss a guarded prompt if the card disappears.
 * Evidence: D_00209C10 gates the card check. func_0D8390 receives the three strings and
 *   func_0D7E98 supplies the choice saved in D_00209C0C.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0C93F0
 */
extern unsigned char D_00209C10;
extern int D_00209C00;
extern int D_00209C04;
extern int D_00209C08;
extern unsigned int D_00209C0C;
extern int func_130C40(int unused);
extern void func_0D8390(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D83C8(int a0);
extern unsigned int func_0D7E98(void);
extern unsigned int func_0D7EA8(void);
extern void func_0D8170(int a0);
extern void func_133590(char *record);

void func_0C8668(char *o)
{
    unsigned int n;

    if (D_00209C10 != 0) {
        if (func_130C40(0) == 0) {
            func_0D8170(0);
            func_133590(o);
            return;
        }
    }
    func_0D8390(3, (const char *)D_00209C00, (const char *)D_00209C04, (const char *)D_00209C08);
    func_0D83C8(10);
    D_00209C0C = func_0D7E98();
    if (func_0D7EA8() != 0) {
        n = func_0D7E98();
        if (n != 0) {
            if (n < 3) {
                func_0D8170(0);
                func_133590(o);
            }
        } else {
            func_0D83C8(4);
        }
    } else {
        func_133590(o);
    }
}
