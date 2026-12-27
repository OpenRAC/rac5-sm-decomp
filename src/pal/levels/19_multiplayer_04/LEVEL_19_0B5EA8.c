/* RAC5 role
 * Symbol: func_0B5EA8
 * Name: HandleSavePrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Checks card status before displaying message 0x1AA1 with choice 0x164B.
 *   Answer one can route through state 19 with a saved destination of 26, otherwise
 *   either answer leads to state 30.
 * Evidence: func_110118 checks for a busy card. D_001AFDA8 selects the alternate route
 *   after func_0C5A28 returns one.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B6BA0
 */
extern unsigned char D_001AFDA8;
extern int D_001AFE0C;

extern int func_110118(int a);
extern int func_1102F8(int a);
extern void func_112438(void *o, int state);
extern void func_112450(void *o, int state);
extern int func_10F9D0(int id);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5F58(int a);
extern int func_0C5A28(void);
extern int func_0C5A38(void);
extern void func_0C5D00(int a);

void func_0B5EA8(void *o)
{
    int a;
    int b;

    if (func_110118(1)) {
        func_112438(o, 0x1C);
        return;
    }
    if (func_1102F8(0)) {
        func_112450(o, 0x1D);
        return;
    }
    a = func_10F9D0(0x1AA1);
    b = func_10F9D0(0x164B);
    func_0C5F20(1, (const char *)a, (const char *)b, 0);
    func_0C5F58(0xA);
    a = func_0C5A28();
    if (func_0C5A38() != 0) {
        switch (a) {
        case 1:
            func_0C5D00(0);
            if (D_001AFDA8 != 0) {
                D_001AFE0C = 0x1A;
                func_112450(o, 0x13);
            } else {
                func_112450(o, 0x1E);
            }
            break;
        case 2:
            func_0C5D00(0);
            func_112450(o, 0x1E);
            break;
        }
    }
}
