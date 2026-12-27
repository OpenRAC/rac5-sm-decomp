/* RAC5 role
 * Symbol: func_0CE270
 * Name: HandleSavePrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Checks card status before displaying message 0x1AA1 with choice 0x164B.
 *   Answer one can route through state 19 with a saved destination of 26, otherwise
 *   either answer leads to state 30.
 * Evidence: func_138FA8 checks for a busy card. D_00215B70 selects the alternate route
 *   after func_0DD3E8 returns one.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CEFF8
 */
extern unsigned char D_00215B70;
extern int D_00215BD4;

extern int func_138FA8(int a);
extern int func_139190(int a);
extern void func_13BA78(void *o, int state);
extern void func_13BA90(void *o, int state);
extern int func_138860(int id);
extern void func_0DD8E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DD918(int a);
extern int func_0DD3E8(void);
extern int func_0DD3F8(void);
extern void func_0DD6C0(int a);

void func_0CE270(void *o)
{
    int a;
    int b;

    if (func_138FA8(1)) {
        func_13BA78(o, 0x1C);
        return;
    }
    if (func_139190(0)) {
        func_13BA90(o, 0x1D);
        return;
    }
    a = func_138860(0x1AA1);
    b = func_138860(0x164B);
    func_0DD8E0(1, (const char *)a, (const char *)b, 0);
    func_0DD918(0xA);
    a = func_0DD3E8();
    if (func_0DD3F8() != 0) {
        switch (a) {
        case 1:
            func_0DD6C0(0);
            if (D_00215B70 != 0) {
                D_00215BD4 = 0x1A;
                func_13BA90(o, 0x13);
            } else {
                func_13BA90(o, 0x1E);
            }
            break;
        case 2:
            func_0DD6C0(0);
            func_13BA90(o, 0x1E);
            break;
        }
    }
}
