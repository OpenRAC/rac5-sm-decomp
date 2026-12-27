/* RAC5 role
 * Symbol: func_0C36F8
 * Name: FinishCardOperation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AB0 while waiting. A nonzero result opens 0x1AAF and enters state
 *   30, while zero clears the pending flag and leaves the menu state.
 * Evidence: func_129378 reads the result after func_1292C8 clears. Only the zero path
 *   calls func_0190A8 with the value from func_0261F0.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C4470
 */
extern unsigned char D_001EFAC8;
extern unsigned char D_001DE31C;

extern int func_1292C8(int a);
extern int func_128B80(int id);
extern void func_0D1850(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D1888(int a);
extern int func_129378(void);
extern int func_0D1D40(int a, int b, int c);
extern int func_1293E8(void);
extern void func_129688(void);
extern void func_12BDB0(int *p, int a);
extern void func_1296E0(int a);
extern void func_0266E8(void);
extern int func_129850(int a, int unused);
extern int func_129460(void);
extern void func_025FA0(void);
extern int func_0261F0(void);
extern int func_0190A8(int a, int b);
extern void func_12BDE0(int *p);

void func_0C36F8(int *p)
{
    if (func_1292C8(1) != 0) {
        func_0D1850(0, (const char *)(func_128B80(0x1AB0)), 0, 0);
        func_0D1888(4);
    } else if (func_129378() != 0) {
        func_0D1D40(2, 0x1AAF, 0x164B);
        func_1293E8();
        func_129688();
        D_001EFAC8 = 1;
        func_12BDB0(p, 0x1E);
        func_1296E0(1);
    } else {
        func_0266E8();
        func_129850(0, 1);
        D_001DE31C = 0;
        func_129460();
        func_025FA0();
        func_0190A8(func_0261F0(), 0);
        func_1296E0(1);
        func_12BDE0(p);
    }
}
