/* RAC5 role
 * Symbol: func_0A1F98
 * Name: FinishCardOperation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AB0 while waiting. A nonzero result opens 0x1AAF and enters state
 *   30, while zero clears the pending flag and leaves the menu state.
 * Evidence: func_0E2910 reads the result after func_0E2860 clears. Only the zero path
 *   calls func_0169D0 with the value from func_022480.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A2C20
 */
extern unsigned char D_00111320;
extern unsigned char D_000FD58C;

extern int func_0E2860(int a);
extern int func_0E2118(int id);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B0BB0(int a);
extern int func_0E2910(void);
extern int func_0B1068(int a, int b, int c);
extern int func_0E2980(void);
extern void func_0E2B58(void);
extern void func_0E4B98(int *p, int a);
extern void func_0E2B80(int a);
extern void func_022840(void);
extern int func_0E2C40(int a, int unused);
extern int func_0E29E0(void);
extern void func_022288(void);
extern int func_022480(void);
extern int func_0169D0(int a, int b);
extern void func_0E4BC8(int *p);

void func_0A1F98(int *p)
{
    if (func_0E2860(1) != 0) {
        func_0B0B78(0, (const char *)(func_0E2118(0x1AB0)), 0, 0);
        func_0B0BB0(4);
    } else if (func_0E2910() != 0) {
        func_0B1068(2, 0x1AAF, 0x164B);
        func_0E2980();
        func_0E2B58();
        D_00111320 = 1;
        func_0E4B98(p, 0x1E);
        func_0E2B80(1);
    } else {
        func_022840();
        func_0E2C40(0, 1);
        D_000FD58C = 0;
        func_0E29E0();
        func_022288();
        func_0169D0(func_022480(), 0);
        func_0E2B80(1);
        func_0E4BC8(p);
    }
}
