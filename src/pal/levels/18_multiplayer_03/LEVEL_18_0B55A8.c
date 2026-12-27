/* RAC5 role
 * Symbol: func_0B55A8
 * Name: HandleSavePrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Checks card status before displaying message 0x1AA1 with choice 0x164B.
 *   Answer one can route through state 19 with a saved destination of 26, otherwise
 *   either answer leads to state 30.
 * Evidence: func_10E728 checks for a busy card. D_001B00A8 selects the alternate route
 *   after func_0C5128 returns one.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B62A0
 */
extern unsigned char D_001B00A8;
extern int D_001B010C;

extern int func_10E728(int a);
extern int func_10E908(int a);
extern void func_110A48(void *o, int state);
extern void func_110A60(void *o, int state);
extern int func_10DFE0(int id);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5658(int a);
extern int func_0C5128(void);
extern int func_0C5138(void);
extern void func_0C5400(int a);

void func_0B55A8(void *o)
{
    int a;
    int b;

    if (func_10E728(1)) {
        func_110A48(o, 0x1C);
        return;
    }
    if (func_10E908(0)) {
        func_110A60(o, 0x1D);
        return;
    }
    a = func_10DFE0(0x1AA1);
    b = func_10DFE0(0x164B);
    func_0C5620(1, (const char *)a, (const char *)b, 0);
    func_0C5658(0xA);
    a = func_0C5128();
    if (func_0C5138() != 0) {
        switch (a) {
        case 1:
            func_0C5400(0);
            if (D_001B00A8 != 0) {
                D_001B010C = 0x1A;
                func_110A60(o, 0x13);
            } else {
                func_110A60(o, 0x1E);
            }
            break;
        case 2:
            func_0C5400(0);
            func_110A60(o, 0x1E);
            break;
        }
    }
}
