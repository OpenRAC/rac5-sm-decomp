/* RAC5 role
 * Symbol: func_0CF708
 * Name: FinishCardOperation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AB0 while waiting. A nonzero result opens 0x1AAF and enters state
 *   30, while zero clears the pending flag and leaves the menu state.
 * Evidence: func_139058 reads the result after func_138FA8 clears. Only the zero path
 *   calls func_01B208 with the value from func_028428.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0D0490
 */
extern unsigned char D_00215B88;
extern unsigned char D_0020409C;

extern int func_138FA8(int a);
extern int func_138860(int id);
extern void func_0DD8E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DD918(int a);
extern int func_139058(void);
extern int func_0DDDD0(int a, int b, int c);
extern int func_1390C8(void);
extern void func_139368(void);
extern void func_13BA90(int *p, int a);
extern void func_1393C0(int a);
extern void func_028920(void);
extern int func_139530(int a, int unused);
extern int func_139140(void);
extern void func_0281D8(void);
extern int func_028428(void);
extern int func_01B208(int a, int b);
extern void func_13BAC0(int *p);

void func_0CF708(int *p)
{
    if (func_138FA8(1) != 0) {
        func_0DD8E0(0, (const char *)(func_138860(0x1AB0)), 0, 0);
        func_0DD918(4);
    } else if (func_139058() != 0) {
        func_0DDDD0(2, 0x1AAF, 0x164B);
        func_1390C8();
        func_139368();
        D_00215B88 = 1;
        func_13BA90(p, 0x1E);
        func_1393C0(1);
    } else {
        func_028920();
        func_139530(0, 1);
        D_0020409C = 0;
        func_139140();
        func_0281D8();
        func_01B208(func_028428(), 0);
        func_1393C0(1);
        func_13BAC0(p);
    }
}
