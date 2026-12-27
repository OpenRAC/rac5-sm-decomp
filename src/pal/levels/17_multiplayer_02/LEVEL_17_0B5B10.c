/* RAC5 role
 * Symbol: func_0B5B10
 * Name: HandleSavePrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Checks card status before displaying message 0x1AA1 with choice 0x164B.
 *   Answer one can route through state 19 with a saved destination of 26, otherwise
 *   either answer leads to state 30.
 * Evidence: func_10EFF0 checks for a busy card. D_001A2228 selects the alternate route
 *   after func_0C5690 returns one.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B6808
 */
extern unsigned char D_001A2228;
extern int D_001A228C;

extern int func_10EFF0(int a);
extern int func_10F1D0(int a);
extern void func_111310(void *o, int state);
extern void func_111328(void *o, int state);
extern int func_10E8A8(int id);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5BC0(int a);
extern int func_0C5690(void);
extern int func_0C56A0(void);
extern void func_0C5968(int a);

void func_0B5B10(void *o)
{
    int a;
    int b;

    if (func_10EFF0(1)) {
        func_111310(o, 0x1C);
        return;
    }
    if (func_10F1D0(0)) {
        func_111328(o, 0x1D);
        return;
    }
    a = func_10E8A8(0x1AA1);
    b = func_10E8A8(0x164B);
    func_0C5B88(1, (const char *)a, (const char *)b, 0);
    func_0C5BC0(0xA);
    a = func_0C5690();
    if (func_0C56A0() != 0) {
        switch (a) {
        case 1:
            func_0C5968(0);
            if (D_001A2228 != 0) {
                D_001A228C = 0x1A;
                func_111328(o, 0x13);
            } else {
                func_111328(o, 0x1E);
            }
            break;
        case 2:
            func_0C5968(0);
            func_111328(o, 0x1E);
            break;
        }
    }
}
