/* RAC5 role
 * Symbol: func_0C8DA0
 * Name: HandleSavePrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Checks card status before displaying message 0x1AA1 with choice 0x164B.
 *   Answer one can route through state 19 with a saved destination of 26, otherwise
 *   either answer leads to state 30.
 * Evidence: func_130A58 checks for a busy card. D_00209BB0 selects the alternate route
 *   after func_0D7E98 returns one.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0C9B28
 */
extern unsigned char D_00209BB0;
extern int D_00209C14;

extern int func_130A58(int a);
extern int func_130C40(int a);
extern void func_133548(void *o, int state);
extern void func_133560(void *o, int state);
extern int func_130310(int id);
extern void func_0D8390(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D83C8(int a);
extern int func_0D7E98(void);
extern int func_0D7EA8(void);
extern void func_0D8170(int a);

void func_0C8DA0(void *o)
{
    int a;
    int b;

    if (func_130A58(1)) {
        func_133548(o, 0x1C);
        return;
    }
    if (func_130C40(0)) {
        func_133560(o, 0x1D);
        return;
    }
    a = func_130310(0x1AA1);
    b = func_130310(0x164B);
    func_0D8390(1, (const char *)a, (const char *)b, 0);
    func_0D83C8(0xA);
    a = func_0D7E98();
    if (func_0D7EA8() != 0) {
        switch (a) {
        case 1:
            func_0D8170(0);
            if (D_00209BB0 != 0) {
                D_00209C14 = 0x1A;
                func_133560(o, 0x13);
            } else {
                func_133560(o, 0x1E);
            }
            break;
        case 2:
            func_0D8170(0);
            func_133560(o, 0x1E);
            break;
        }
    }
}
