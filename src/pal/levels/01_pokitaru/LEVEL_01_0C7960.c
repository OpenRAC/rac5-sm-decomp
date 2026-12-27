/* RAC5 role
 * Symbol: func_0C7960
 * Name: HandleSavePrompt
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Checks card status before displaying message 0x1AA1 with choice 0x164B.
 *   Answer one can route through state 19 with a saved destination of 26, otherwise
 *   either answer leads to state 30.
 * Evidence: func_132BF8 checks for a busy card. D_00200BB0 selects the alternate route
 *   after func_0D6A58 returns one.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C86E8
 */
extern unsigned char D_00200BB0;
extern int D_00200C14;

extern int func_132BF8(int a);
extern int func_132DE0(int a);
extern void func_1356C8(void *o, int state);
extern void func_1356E0(void *o, int state);
extern int func_1324B0(int id);
extern void func_0D6F50(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D6F88(int a);
extern int func_0D6A58(void);
extern int func_0D6A68(void);
extern void func_0D6D30(int a);

void func_0C7960(void *o)
{
    int a;
    int b;

    if (func_132BF8(1)) {
        func_1356C8(o, 0x1C);
        return;
    }
    if (func_132DE0(0)) {
        func_1356E0(o, 0x1D);
        return;
    }
    a = func_1324B0(0x1AA1);
    b = func_1324B0(0x164B);
    func_0D6F50(1, (const char *)a, (const char *)b, 0);
    func_0D6F88(0xA);
    a = func_0D6A58();
    if (func_0D6A68() != 0) {
        switch (a) {
        case 1:
            func_0D6D30(0);
            if (D_00200BB0 != 0) {
                D_00200C14 = 0x1A;
                func_1356E0(o, 0x13);
            } else {
                func_1356E0(o, 0x1E);
            }
            break;
        case 2:
            func_0D6D30(0);
            func_1356E0(o, 0x1E);
            break;
        }
    }
}
