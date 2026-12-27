/* RAC5 role
 * Symbol: func_0B7A68
 * Name: FinishCardOperation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AB0 while waiting. A nonzero result opens 0x1AAF and enters state
 *   30, while zero clears the pending flag and leaves the menu state.
 * Evidence: func_10FB28 reads the result after func_10FA78 clears. Only the zero path
 *   calls func_018C18 with the value from func_025960.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B8760
 */
extern unsigned char D_001AEC40;
extern unsigned char D_0019AEA4;

extern int func_10FA78(int a);
extern int func_10F330(int id);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C6680(int a);
extern int func_10FB28(void);
extern int func_0C6B38(int a, int b, int c);
extern int func_10FB98(void);
extern void func_10FD70(void);
extern void func_111DB0(int *p, int a);
extern void func_10FD98(int a);
extern void func_025D20(void);
extern int func_10FE58(int a, int unused);
extern int func_10FBF8(void);
extern void func_025710(void);
extern int func_025960(void);
extern int func_018C18(int a, int b);
extern void func_111DE0(int *p);

void func_0B7A68(int *p)
{
    if (func_10FA78(1) != 0) {
        func_0C6648(0, (const char *)(func_10F330(0x1AB0)), 0, 0);
        func_0C6680(4);
    } else if (func_10FB28() != 0) {
        func_0C6B38(2, 0x1AAF, 0x164B);
        func_10FB98();
        func_10FD70();
        D_001AEC40 = 1;
        func_111DB0(p, 0x1E);
        func_10FD98(1);
    } else {
        func_025D20();
        func_10FE58(0, 1);
        D_0019AEA4 = 0;
        func_10FBF8();
        func_025710();
        func_018C18(func_025960(), 0);
        func_10FD98(1);
        func_111DE0(p);
    }
}
