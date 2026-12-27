/* RAC5 role
 * Symbol: func_0B6A40
 * Name: FinishCardOperation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AB0 while waiting. A nonzero result opens 0x1AAF and enters state
 *   30, while zero clears the pending flag and leaves the menu state.
 * Evidence: func_10E7D8 reads the result after func_10E728 clears. Only the zero path
 *   calls func_018260 with the value from func_024F10.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B7738
 */
extern unsigned char D_001B00C0;
extern unsigned char D_0019C324;

extern int func_10E728(int a);
extern int func_10DFE0(int id);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5658(int a);
extern int func_10E7D8(void);
extern int func_0C5B10(int a, int b, int c);
extern int func_10E848(void);
extern void func_10EA20(void);
extern void func_110A60(int *p, int a);
extern void func_10EA48(int a);
extern void func_0252D0(void);
extern int func_10EB08(int a, int unused);
extern int func_10E8A8(void);
extern void func_024CC0(void);
extern int func_024F10(void);
extern int func_018260(int a, int b);
extern void func_110A90(int *p);

void func_0B6A40(int *p)
{
    if (func_10E728(1) != 0) {
        func_0C5620(0, (const char *)(func_10DFE0(0x1AB0)), 0, 0);
        func_0C5658(4);
    } else if (func_10E7D8() != 0) {
        func_0C5B10(2, 0x1AAF, 0x164B);
        func_10E848();
        func_10EA20();
        D_001B00C0 = 1;
        func_110A60(p, 0x1E);
        func_10EA48(1);
    } else {
        func_0252D0();
        func_10EB08(0, 1);
        D_0019C324 = 0;
        func_10E8A8();
        func_024CC0();
        func_018260(func_024F10(), 0);
        func_10EA48(1);
        func_110A90(p);
    }
}
