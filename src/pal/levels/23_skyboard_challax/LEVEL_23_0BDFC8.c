/* RAC5 role
 * Symbol: func_0BDFC8
 * Name: UpdateCardPrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the stored question and both answers, save the selection and close on
 *   either answer. Dismiss a guarded prompt if the card disappears.
 * Evidence: D_001D4010 gates the card check. func_0CDD80 receives the three strings and
 *   func_0CD888 supplies the choice saved in D_001D400C.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0BECE0
 */
extern unsigned char D_001D4010;
extern int D_001D4000;
extern int D_001D4004;
extern int D_001D4008;
extern unsigned int D_001D400C;
extern int func_124558(int unused);
extern void func_0CDD80(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0CDDB8(int a0);
extern unsigned int func_0CD888(void);
extern unsigned int func_0CD898(void);
extern void func_0CDB60(int a0);
extern void func_126E88(char *record);

void func_0BDFC8(char *o)
{
    unsigned int n;

    if (D_001D4010 != 0) {
        if (func_124558(0) == 0) {
            func_0CDB60(0);
            func_126E88(o);
            return;
        }
    }
    func_0CDD80(3, (const char *)D_001D4000, (const char *)D_001D4004, (const char *)D_001D4008);
    func_0CDDB8(10);
    D_001D400C = func_0CD888();
    if (func_0CD898() != 0) {
        n = func_0CD888();
        if (n != 0) {
            if (n < 3) {
                func_0CDB60(0);
                func_126E88(o);
            }
        } else {
            func_0CDDB8(4);
        }
    } else {
        func_126E88(o);
    }
}
