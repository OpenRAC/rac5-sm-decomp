/* RAC5 role
 * Symbol: func_0CE610
 * Name: FinishCardOperation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AB0 while waiting. A nonzero result opens 0x1AAF and enters state
 *   30, while zero clears the pending flag and leaves the menu state.
 * Evidence: func_13F128 reads the result after func_13F078 clears. Only the zero path
 *   calls func_01A528 with the value from func_0278D0.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CF398
 */
extern unsigned char D_0021A088;
extern unsigned char D_0020859C;

extern int func_13F078(int a);
extern int func_13E930(int id);
extern void func_0DC800(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DC838(int a);
extern int func_13F128(void);
extern int func_0DCD00(int a, int b, int c);
extern int func_13F198(void);
extern void func_13F438(void);
extern void func_141B60(int *p, int a);
extern void func_13F490(int a);
extern void func_027DC8(void);
extern int func_13F600(int a, int unused);
extern int func_13F210(void);
extern void func_027680(void);
extern int func_0278D0(void);
extern int func_01A528(int a, int b);
extern void func_141B90(int *p);

void func_0CE610(int *p)
{
    if (func_13F078(1) != 0) {
        func_0DC800(0, (const char *)(func_13E930(0x1AB0)), 0, 0);
        func_0DC838(4);
    } else if (func_13F128() != 0) {
        func_0DCD00(2, 0x1AAF, 0x164B);
        func_13F198();
        func_13F438();
        D_0021A088 = 1;
        func_141B60(p, 0x1E);
        func_13F490(1);
    } else {
        func_027DC8();
        func_13F600(0, 1);
        D_0020859C = 0;
        func_13F210();
        func_027680();
        func_01A528(func_0278D0(), 0);
        func_13F490(1);
        func_141B90(p);
    }
}
