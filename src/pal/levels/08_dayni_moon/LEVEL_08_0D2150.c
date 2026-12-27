/* RAC5 role
 * Symbol: func_0D2150
 * Name: UpdateCardPrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the stored question and both answers, save the selection and close on
 *   either answer. Dismiss a guarded prompt if the card disappears.
 * Evidence: D_00249AD0 gates the card check. func_0E1F10 receives the three strings and
 *   func_0E1A18 supplies the choice saved in D_00249ACC.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D2ED8
 */
extern unsigned char D_00249AD0;
extern int D_00249AC0;
extern int D_00249AC4;
extern int D_00249AC8;
extern unsigned int D_00249ACC;
extern int func_144318(int unused);
extern void func_0E1F10(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0E1F48(int a0);
extern unsigned int func_0E1A18(void);
extern unsigned int func_0E1A28(void);
extern void func_0E1CF0(int a0);
extern void func_146C48(char *record);

void func_0D2150(char *o)
{
    unsigned int n;

    if (D_00249AD0 != 0) {
        if (func_144318(0) == 0) {
            func_0E1CF0(0);
            func_146C48(o);
            return;
        }
    }
    func_0E1F10(3, (const char *)D_00249AC0, (const char *)D_00249AC4, (const char *)D_00249AC8);
    func_0E1F48(10);
    D_00249ACC = func_0E1A18();
    if (func_0E1A28() != 0) {
        n = func_0E1A18();
        if (n != 0) {
            if (n < 3) {
                func_0E1CF0(0);
                func_146C48(o);
            }
        } else {
            func_0E1F48(4);
        }
    } else {
        func_146C48(o);
    }
}
