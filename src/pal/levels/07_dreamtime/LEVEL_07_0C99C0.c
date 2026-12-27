/* RAC5 role
 * Symbol: func_0C99C0
 * Name: HandleSavePrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Checks card status before displaying message 0x1AA1 with choice 0x164B.
 *   Answer one can route through state 19 with a saved destination of 26, otherwise
 *   either answer leads to state 30.
 * Evidence: func_135BF8 checks for a busy card. D_00214EB0 selects the alternate route
 *   after func_0D8AB8 returns one.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CA748
 */
extern unsigned char D_00214EB0;
extern int D_00214F14;

extern int func_135BF8(int a);
extern int func_135DE0(int a);
extern void func_1386C8(void *o, int state);
extern void func_1386E0(void *o, int state);
extern int func_1354B0(int id);
extern void func_0D8FB0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D8FE8(int a);
extern int func_0D8AB8(void);
extern int func_0D8AC8(void);
extern void func_0D8D90(int a);

void func_0C99C0(void *o)
{
    int a;
    int b;

    if (func_135BF8(1)) {
        func_1386C8(o, 0x1C);
        return;
    }
    if (func_135DE0(0)) {
        func_1386E0(o, 0x1D);
        return;
    }
    a = func_1354B0(0x1AA1);
    b = func_1354B0(0x164B);
    func_0D8FB0(1, (const char *)a, (const char *)b, 0);
    func_0D8FE8(0xA);
    a = func_0D8AB8();
    if (func_0D8AC8() != 0) {
        switch (a) {
        case 1:
            func_0D8D90(0);
            if (D_00214EB0 != 0) {
                D_00214F14 = 0x1A;
                func_1386E0(o, 0x13);
            } else {
                func_1386E0(o, 0x1E);
            }
            break;
        case 2:
            func_0D8D90(0);
            func_1386E0(o, 0x1E);
            break;
        }
    }
}
