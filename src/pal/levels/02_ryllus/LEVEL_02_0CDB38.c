/* RAC5 role
 * Symbol: func_0CDB38
 * Name: UpdateCardPrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the stored question and both answers, save the selection and close on
 *   either answer. Dismiss a guarded prompt if the card disappears.
 * Evidence: D_00215BD0 gates the card check. func_0DD8E0 receives the three strings and
 *   func_0DD3E8 supplies the choice saved in D_00215BCC.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CE8C0
 */
extern unsigned char D_00215BD0;
extern int D_00215BC0;
extern int D_00215BC4;
extern int D_00215BC8;
extern unsigned int D_00215BCC;
extern int func_139190(int unused);
extern void func_0DD8E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DD918(int a0);
extern unsigned int func_0DD3E8(void);
extern unsigned int func_0DD3F8(void);
extern void func_0DD6C0(int a0);
extern void func_13BAC0(char *record);

void func_0CDB38(char *o)
{
    unsigned int n;

    if (D_00215BD0 != 0) {
        if (func_139190(0) == 0) {
            func_0DD6C0(0);
            func_13BAC0(o);
            return;
        }
    }
    func_0DD8E0(3, (const char *)D_00215BC0, (const char *)D_00215BC4, (const char *)D_00215BC8);
    func_0DD918(10);
    D_00215BCC = func_0DD3E8();
    if (func_0DD3F8() != 0) {
        n = func_0DD3E8();
        if (n != 0) {
            if (n < 3) {
                func_0DD6C0(0);
                func_13BAC0(o);
            }
        } else {
            func_0DD918(4);
        }
    } else {
        func_13BAC0(o);
    }
}
