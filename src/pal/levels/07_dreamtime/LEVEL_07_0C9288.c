/* RAC5 role
 * Symbol: func_0C9288
 * Name: UpdateCardPrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the stored question and both answers, save the selection and close on
 *   either answer. Dismiss a guarded prompt if the card disappears.
 * Evidence: D_00214F10 gates the card check. func_0D8FB0 receives the three strings and
 *   func_0D8AB8 supplies the choice saved in D_00214F0C.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CA010
 */
extern unsigned char D_00214F10;
extern int D_00214F00;
extern int D_00214F04;
extern int D_00214F08;
extern unsigned int D_00214F0C;
extern int func_135DE0(int unused);
extern void func_0D8FB0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D8FE8(int a0);
extern unsigned int func_0D8AB8(void);
extern unsigned int func_0D8AC8(void);
extern void func_0D8D90(int a0);
extern void func_138710(char *record);

void func_0C9288(char *o)
{
    unsigned int n;

    if (D_00214F10 != 0) {
        if (func_135DE0(0) == 0) {
            func_0D8D90(0);
            func_138710(o);
            return;
        }
    }
    func_0D8FB0(3, (const char *)D_00214F00, (const char *)D_00214F04, (const char *)D_00214F08);
    func_0D8FE8(10);
    D_00214F0C = func_0D8AB8();
    if (func_0D8AC8() != 0) {
        n = func_0D8AB8();
        if (n != 0) {
            if (n < 3) {
                func_0D8D90(0);
                func_138710(o);
            }
        } else {
            func_0D8FE8(4);
        }
    } else {
        func_138710(o);
    }
}
