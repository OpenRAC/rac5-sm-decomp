/* RAC5 role
 * Symbol: func_0B72A8
 * Name: FinishCardOperation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AB0 while waiting. A nonzero result opens 0x1AAF and enters state
 *   30, while zero clears the pending flag and leaves the menu state.
 * Evidence: func_10A178 reads the result after func_10A0C8 clears. Only the zero path
 *   calls func_016EC0 with the value from func_0225D0.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B7FC0
 */
extern unsigned char D_0015FF48;
extern unsigned char D_0014E79C;

extern int func_10A0C8(int a);
extern int func_109980(int id);
extern void func_0C5490(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C54C8(int a);
extern int func_10A178(void);
extern int func_0C5980(int a, int b, int c);
extern int func_10A1E8(void);
extern void func_10A488(void);
extern void func_10CBB0(int *p, int a);
extern void func_10A4E0(int a);
extern void func_0229F8(void);
extern int func_10A650(int a, int unused);
extern int func_10A260(void);
extern void func_022380(void);
extern int func_0225D0(void);
extern int func_016EC0(int a, int b);
extern void func_10CBE0(int *p);

void func_0B72A8(int *p)
{
    if (func_10A0C8(1) != 0) {
        func_0C5490(0, (const char *)(func_109980(0x1AB0)), 0, 0);
        func_0C54C8(4);
    } else if (func_10A178() != 0) {
        func_0C5980(2, 0x1AAF, 0x164B);
        func_10A1E8();
        func_10A488();
        D_0015FF48 = 1;
        func_10CBB0(p, 0x1E);
        func_10A4E0(1);
    } else {
        func_0229F8();
        func_10A650(0, 1);
        D_0014E79C = 0;
        func_10A260();
        func_022380();
        func_016EC0(func_0225D0(), 0);
        func_10A4E0(1);
        func_10CBE0(p);
    }
}
