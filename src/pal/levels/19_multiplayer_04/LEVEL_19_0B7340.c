/* RAC5 role
 * Symbol: func_0B7340
 * Name: FinishCardOperation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AB0 while waiting. A nonzero result opens 0x1AAF and enters state
 *   30, while zero clears the pending flag and leaves the menu state.
 * Evidence: func_1101C8 reads the result after func_110118 clears. Only the zero path
 *   calls func_018918 with the value from func_025508.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B8038
 */
extern unsigned char D_001AFDC0;
extern unsigned char D_0019C024;

extern int func_110118(int a);
extern int func_10F9D0(int id);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5F58(int a);
extern int func_1101C8(void);
extern int func_0C6410(int a, int b, int c);
extern int func_110238(void);
extern void func_110410(void);
extern void func_112450(int *p, int a);
extern void func_110438(int a);
extern void func_0258C8(void);
extern int func_1104F8(int a, int unused);
extern int func_110298(void);
extern void func_0252B8(void);
extern int func_025508(void);
extern int func_018918(int a, int b);
extern void func_112480(int *p);

void func_0B7340(int *p)
{
    if (func_110118(1) != 0) {
        func_0C5F20(0, (const char *)(func_10F9D0(0x1AB0)), 0, 0);
        func_0C5F58(4);
    } else if (func_1101C8() != 0) {
        func_0C6410(2, 0x1AAF, 0x164B);
        func_110238();
        func_110410();
        D_001AFDC0 = 1;
        func_112450(p, 0x1E);
        func_110438(1);
    } else {
        func_0258C8();
        func_1104F8(0, 1);
        D_0019C024 = 0;
        func_110298();
        func_0252B8();
        func_018918(func_025508(), 0);
        func_110438(1);
        func_112480(p);
    }
}
