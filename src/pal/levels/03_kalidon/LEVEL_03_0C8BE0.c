/* RAC5 role
 * Symbol: func_0C8BE0
 * Name: FinishCardOperation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AB0 while waiting. A nonzero result opens 0x1AAF and enters state
 *   30, while zero clears the pending flag and leaves the menu state.
 * Evidence: func_131070 reads the result after func_130FC0 clears. Only the zero path
 *   calls func_01A610 with the value from func_027B20.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C9968
 */
extern unsigned char D_00219248;
extern unsigned char D_00207A9C;

extern int func_130FC0(int a);
extern int func_130878(int id);
extern void func_0D6D38(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D6D70(int a);
extern int func_131070(void);
extern int func_0D7228(int a, int b, int c);
extern int func_1310E0(void);
extern void func_131380(void);
extern void func_133AA8(int *p, int a);
extern void func_1313D8(int a);
extern void func_028018(void);
extern int func_131548(int a, int unused);
extern int func_131158(void);
extern void func_0278D0(void);
extern int func_027B20(void);
extern int func_01A610(int a, int b);
extern void func_133AD8(int *p);

void func_0C8BE0(int *p)
{
    if (func_130FC0(1) != 0) {
        func_0D6D38(0, (const char *)(func_130878(0x1AB0)), 0, 0);
        func_0D6D70(4);
    } else if (func_131070() != 0) {
        func_0D7228(2, 0x1AAF, 0x164B);
        func_1310E0();
        func_131380();
        D_00219248 = 1;
        func_133AA8(p, 0x1E);
        func_1313D8(1);
    } else {
        func_028018();
        func_131548(0, 1);
        D_00207A9C = 0;
        func_131158();
        func_0278D0();
        func_01A610(func_027B20(), 0);
        func_1313D8(1);
        func_133AD8(p);
    }
}
