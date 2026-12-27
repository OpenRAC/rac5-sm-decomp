/* RAC5 role
 * Symbol: func_0CA238
 * Name: FinishCardOperation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AB0 while waiting. A nonzero result opens 0x1AAF and enters state
 *   30, while zero clears the pending flag and leaves the menu state.
 * Evidence: func_130B08 reads the result after func_130A58 clears. Only the zero path
 *   calls func_019F28 with the value from func_027520.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0CAFC0
 */
extern unsigned char D_00209BC8;
extern unsigned char D_001F841C;

extern int func_130A58(int a);
extern int func_130310(int id);
extern void func_0D8390(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D83C8(int a);
extern int func_130B08(void);
extern int func_0D8880(int a, int b, int c);
extern int func_130B78(void);
extern void func_130E18(void);
extern void func_133560(int *p, int a);
extern void func_130E70(int a);
extern void func_027A18(void);
extern int func_130FE0(int a, int unused);
extern int func_130BF0(void);
extern void func_0272D0(void);
extern int func_027520(void);
extern int func_019F28(int a, int b);
extern void func_133590(int *p);

void func_0CA238(int *p)
{
    if (func_130A58(1) != 0) {
        func_0D8390(0, (const char *)(func_130310(0x1AB0)), 0, 0);
        func_0D83C8(4);
    } else if (func_130B08() != 0) {
        func_0D8880(2, 0x1AAF, 0x164B);
        func_130B78();
        func_130E18();
        D_00209BC8 = 1;
        func_133560(p, 0x1E);
        func_130E70(1);
    } else {
        func_027A18();
        func_130FE0(0, 1);
        D_001F841C = 0;
        func_130BF0();
        func_0272D0();
        func_019F28(func_027520(), 0);
        func_130E70(1);
        func_133590(p);
    }
}
