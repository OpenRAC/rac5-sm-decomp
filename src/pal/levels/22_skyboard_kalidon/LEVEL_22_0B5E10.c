/* RAC5 role
 * Symbol: func_0B5E10
 * Name: HandleSavePrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Checks card status before displaying message 0x1AA1 with choice 0x164B.
 *   Answer one can route through state 19 with a saved destination of 26, otherwise
 *   either answer leads to state 30.
 * Evidence: func_10A0C8 checks for a busy card. D_0015FF30 selects the alternate route
 *   after func_0C4F98 returns one.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B6B28
 */
extern unsigned char D_0015FF30;
extern int D_0015FF94;

extern int func_10A0C8(int a);
extern int func_10A2B0(int a);
extern void func_10CB98(void *o, int state);
extern void func_10CBB0(void *o, int state);
extern int func_109980(int id);
extern void func_0C5490(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C54C8(int a);
extern int func_0C4F98(void);
extern int func_0C4FA8(void);
extern void func_0C5270(int a);

void func_0B5E10(void *o)
{
    int a;
    int b;

    if (func_10A0C8(1)) {
        func_10CB98(o, 0x1C);
        return;
    }
    if (func_10A2B0(0)) {
        func_10CBB0(o, 0x1D);
        return;
    }
    a = func_109980(0x1AA1);
    b = func_109980(0x164B);
    func_0C5490(1, (const char *)a, (const char *)b, 0);
    func_0C54C8(0xA);
    a = func_0C4F98();
    if (func_0C4FA8() != 0) {
        switch (a) {
        case 1:
            func_0C5270(0);
            if (D_0015FF30 != 0) {
                D_0015FF94 = 0x1A;
                func_10CBB0(o, 0x13);
            } else {
                func_10CBB0(o, 0x1E);
            }
            break;
        case 2:
            func_0C5270(0);
            func_10CBB0(o, 0x1E);
            break;
        }
    }
}
