/* RAC5 role
 * Symbol: func_0A9440
 * Name: FinishCardOperation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AB0 while waiting. A nonzero result opens 0x1AAF and enters state
 *   30, while zero clears the pending flag and leaves the menu state.
 * Evidence: func_0F1B70 reads the result after func_0F1AC0 clears. Only the zero path
 *   calls func_016A90 with the value from func_021BF0.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0AA118
 */
extern unsigned char D_00155848;
extern unsigned char D_00144084;

extern int func_0F1AC0(int a);
extern int func_0F1378(int id);
extern void func_0B7590(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B75C8(int a);
extern int func_0F1B70(void);
extern int func_0B7A80(int a, int b, int c);
extern int func_0F1BE0(void);
extern void func_0F1E80(void);
extern void func_0F45A8(int *p, int a);
extern void func_0F1ED8(int a);
extern void func_022018(void);
extern int func_0F2048(int a, int unused);
extern int func_0F1C58(void);
extern void func_0219A0(void);
extern int func_021BF0(void);
extern int func_016A90(int a, int b);
extern void func_0F45D8(int *p);

void func_0A9440(int *p)
{
    if (func_0F1AC0(1) != 0) {
        func_0B7590(0, (const char *)(func_0F1378(0x1AB0)), 0, 0);
        func_0B75C8(4);
    } else if (func_0F1B70() != 0) {
        func_0B7A80(2, 0x1AAF, 0x164B);
        func_0F1BE0();
        func_0F1E80();
        D_00155848 = 1;
        func_0F45A8(p, 0x1E);
        func_0F1ED8(1);
    } else {
        func_022018();
        func_0F2048(0, 1);
        D_00144084 = 0;
        func_0F1C58();
        func_0219A0();
        func_016A90(func_021BF0(), 0);
        func_0F1ED8(1);
        func_0F45D8(p);
    }
}
