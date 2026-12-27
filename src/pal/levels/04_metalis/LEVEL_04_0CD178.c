/* RAC5 role
 * Symbol: func_0CD178
 * Name: HandleSavePrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Checks card status before displaying message 0x1AA1 with choice 0x164B.
 *   Answer one can route through state 19 with a saved destination of 26, otherwise
 *   either answer leads to state 30.
 * Evidence: func_13F078 checks for a busy card. D_0021A070 selects the alternate route
 *   after func_0DC308 returns one.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CDF00
 */
extern unsigned char D_0021A070;
extern int D_0021A0D4;

extern int func_13F078(int a);
extern int func_13F260(int a);
extern void func_141B48(void *o, int state);
extern void func_141B60(void *o, int state);
extern int func_13E930(int id);
extern void func_0DC800(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DC838(int a);
extern int func_0DC308(void);
extern int func_0DC318(void);
extern void func_0DC5E0(int a);

void func_0CD178(void *o)
{
    int a;
    int b;

    if (func_13F078(1)) {
        func_141B48(o, 0x1C);
        return;
    }
    if (func_13F260(0)) {
        func_141B60(o, 0x1D);
        return;
    }
    a = func_13E930(0x1AA1);
    b = func_13E930(0x164B);
    func_0DC800(1, (const char *)a, (const char *)b, 0);
    func_0DC838(0xA);
    a = func_0DC308();
    if (func_0DC318() != 0) {
        switch (a) {
        case 1:
            func_0DC5E0(0);
            if (D_0021A070 != 0) {
                D_0021A0D4 = 0x1A;
                func_141B60(o, 0x13);
            } else {
                func_141B60(o, 0x1E);
            }
            break;
        case 2:
            func_0DC5E0(0);
            func_141B60(o, 0x1E);
            break;
        }
    }
}
