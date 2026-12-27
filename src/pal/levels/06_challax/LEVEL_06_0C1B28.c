/* RAC5 role
 * Symbol: func_0C1B28
 * Name: UpdateCardPrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the stored question and both answers, save the selection and close on
 *   either answer. Dismiss a guarded prompt if the card disappears.
 * Evidence: D_001EFB10 gates the card check. func_0D1850 receives the three strings and
 *   func_0D1358 supplies the choice saved in D_001EFB0C.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C28A0
 */
extern unsigned char D_001EFB10;
extern int D_001EFB00;
extern int D_001EFB04;
extern int D_001EFB08;
extern unsigned int D_001EFB0C;
extern int func_1294B0(int unused);
extern void func_0D1850(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D1888(int a0);
extern unsigned int func_0D1358(void);
extern unsigned int func_0D1368(void);
extern void func_0D1630(int a0);
extern void func_12BDE0(char *record);

void func_0C1B28(char *o)
{
    unsigned int n;

    if (D_001EFB10 != 0) {
        if (func_1294B0(0) == 0) {
            func_0D1630(0);
            func_12BDE0(o);
            return;
        }
    }
    func_0D1850(3, (const char *)D_001EFB00, (const char *)D_001EFB04, (const char *)D_001EFB08);
    func_0D1888(10);
    D_001EFB0C = func_0D1358();
    if (func_0D1368() != 0) {
        n = func_0D1358();
        if (n != 0) {
            if (n < 3) {
                func_0D1630(0);
                func_12BDE0(o);
            }
        } else {
            func_0D1888(4);
        }
    } else {
        func_12BDE0(o);
    }
}
