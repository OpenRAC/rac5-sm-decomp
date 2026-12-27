/* RAC5 role
 * Symbol: func_0C7228
 * Name: UpdateCardPrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the stored question and both answers, save the selection and close on
 *   either answer. Dismiss a guarded prompt if the card disappears.
 * Evidence: D_00200C10 gates the card check. func_0D6F50 receives the three strings and
 *   func_0D6A58 supplies the choice saved in D_00200C0C.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C7FB0
 */
extern unsigned char D_00200C10;
extern int D_00200C00;
extern int D_00200C04;
extern int D_00200C08;
extern unsigned int D_00200C0C;
extern int func_132DE0(int unused);
extern void func_0D6F50(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D6F88(int a0);
extern unsigned int func_0D6A58(void);
extern unsigned int func_0D6A68(void);
extern void func_0D6D30(int a0);
extern void func_135710(char *record);

void func_0C7228(char *o)
{
    unsigned int n;

    if (D_00200C10 != 0) {
        if (func_132DE0(0) == 0) {
            func_0D6D30(0);
            func_135710(o);
            return;
        }
    }
    func_0D6F50(3, (const char *)D_00200C00, (const char *)D_00200C04, (const char *)D_00200C08);
    func_0D6F88(10);
    D_00200C0C = func_0D6A58();
    if (func_0D6A68() != 0) {
        n = func_0D6A58();
        if (n != 0) {
            if (n < 3) {
                func_0D6D30(0);
                func_135710(o);
            }
        } else {
            func_0D6F88(4);
        }
    } else {
        func_135710(o);
    }
}
