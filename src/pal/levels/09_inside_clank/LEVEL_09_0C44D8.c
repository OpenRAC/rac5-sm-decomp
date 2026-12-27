/* RAC5 role
 * Symbol: func_0C44D8
 * Name: UpdateCardPrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the stored question and both answers, save the selection and close on
 *   either answer. Dismiss a guarded prompt if the card disappears.
 * Evidence: D_001EAA10 gates the card check. func_0D4200 receives the three strings and
 *   func_0D3D08 supplies the choice saved in D_001EAA0C.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C5260
 */
extern unsigned char D_001EAA10;
extern int D_001EAA00;
extern int D_001EAA04;
extern int D_001EAA08;
extern unsigned int D_001EAA0C;
extern int func_12BD78(int unused);
extern void func_0D4200(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D4238(int a0);
extern unsigned int func_0D3D08(void);
extern unsigned int func_0D3D18(void);
extern void func_0D3FE0(int a0);
extern void func_12E6A8(char *record);

void func_0C44D8(char *o)
{
    unsigned int n;

    if (D_001EAA10 != 0) {
        if (func_12BD78(0) == 0) {
            func_0D3FE0(0);
            func_12E6A8(o);
            return;
        }
    }
    func_0D4200(3, (const char *)D_001EAA00, (const char *)D_001EAA04, (const char *)D_001EAA08);
    func_0D4238(10);
    D_001EAA0C = func_0D3D08();
    if (func_0D3D18() != 0) {
        n = func_0D3D08();
        if (n != 0) {
            if (n < 3) {
                func_0D3FE0(0);
                func_12E6A8(o);
            }
        } else {
            func_0D4238(4);
        }
    } else {
        func_12E6A8(o);
    }
}
