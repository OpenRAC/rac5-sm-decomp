/* RAC5 role
 * Symbol: func_0C7010
 * Name: UpdateCardPrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the stored question and both answers, save the selection and close on
 *   either answer. Dismiss a guarded prompt if the card disappears.
 * Evidence: D_00219290 gates the card check. func_0D6D38 receives the three strings and
 *   func_0D6840 supplies the choice saved in D_0021928C.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C7D98
 */
extern unsigned char D_00219290;
extern int D_00219280;
extern int D_00219284;
extern int D_00219288;
extern unsigned int D_0021928C;
extern int func_1311A8(int unused);
extern void func_0D6D38(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D6D70(int a0);
extern unsigned int func_0D6840(void);
extern unsigned int func_0D6850(void);
extern void func_0D6B18(int a0);
extern void func_133AD8(char *record);

void func_0C7010(char *o)
{
    unsigned int n;

    if (D_00219290 != 0) {
        if (func_1311A8(0) == 0) {
            func_0D6B18(0);
            func_133AD8(o);
            return;
        }
    }
    func_0D6D38(3, (const char *)D_00219280, (const char *)D_00219284, (const char *)D_00219288);
    func_0D6D70(10);
    D_0021928C = func_0D6840();
    if (func_0D6850() != 0) {
        n = func_0D6840();
        if (n != 0) {
            if (n < 3) {
                func_0D6B18(0);
                func_133AD8(o);
            }
        } else {
            func_0D6D70(4);
        }
    } else {
        func_133AD8(o);
    }
}
