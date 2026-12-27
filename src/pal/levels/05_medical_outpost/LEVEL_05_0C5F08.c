/* RAC5 role
 * Symbol: func_0C5F08
 * Name: HandleSavePrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Checks card status before displaying message 0x1AA1 with choice 0x164B.
 *   Answer one can route through state 19 with a saved destination of 26, otherwise
 *   either answer leads to state 30.
 * Evidence: func_12E570 checks for a busy card. D_001EFF30 selects the alternate route
 *   after func_0D5000 returns one.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C6C80
 */
extern unsigned char D_001EFF30;
extern int D_001EFF94;

extern int func_12E570(int a);
extern int func_12E758(int a);
extern void func_131040(void *o, int state);
extern void func_131058(void *o, int state);
extern int func_12DE28(int id);
extern void func_0D54F8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D5530(int a);
extern int func_0D5000(void);
extern int func_0D5010(void);
extern void func_0D52D8(int a);

void func_0C5F08(void *o)
{
    int a;
    int b;

    if (func_12E570(1)) {
        func_131040(o, 0x1C);
        return;
    }
    if (func_12E758(0)) {
        func_131058(o, 0x1D);
        return;
    }
    a = func_12DE28(0x1AA1);
    b = func_12DE28(0x164B);
    func_0D54F8(1, (const char *)a, (const char *)b, 0);
    func_0D5530(0xA);
    a = func_0D5000();
    if (func_0D5010() != 0) {
        switch (a) {
        case 1:
            func_0D52D8(0);
            if (D_001EFF30 != 0) {
                D_001EFF94 = 0x1A;
                func_131058(o, 0x13);
            } else {
                func_131058(o, 0x1E);
            }
            break;
        case 2:
            func_0D52D8(0);
            func_131058(o, 0x1E);
            break;
        }
    }
}
