/* RAC5 role
 * Symbol: func_0C57D0
 * Name: UpdateCardPrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the stored question and both answers, save the selection and close on
 *   either answer. Dismiss a guarded prompt if the card disappears.
 * Evidence: D_001EFF90 gates the card check. func_0D54F8 receives the three strings and
 *   func_0D5000 supplies the choice saved in D_001EFF8C.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C6548
 */
extern unsigned char D_001EFF90;
extern int D_001EFF80;
extern int D_001EFF84;
extern int D_001EFF88;
extern unsigned int D_001EFF8C;
extern int func_12E758(int unused);
extern void func_0D54F8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D5530(int a0);
extern unsigned int func_0D5000(void);
extern unsigned int func_0D5010(void);
extern void func_0D52D8(int a0);
extern void func_131088(char *record);

void func_0C57D0(char *o)
{
    unsigned int n;

    if (D_001EFF90 != 0) {
        if (func_12E758(0) == 0) {
            func_0D52D8(0);
            func_131088(o);
            return;
        }
    }
    func_0D54F8(3, (const char *)D_001EFF80, (const char *)D_001EFF84, (const char *)D_001EFF88);
    func_0D5530(10);
    D_001EFF8C = func_0D5000();
    if (func_0D5010() != 0) {
        n = func_0D5000();
        if (n != 0) {
            if (n < 3) {
                func_0D52D8(0);
                func_131088(o);
            }
        } else {
            func_0D5530(4);
        }
    } else {
        func_131088(o);
    }
}
