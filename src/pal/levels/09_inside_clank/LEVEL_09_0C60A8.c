/* RAC5 role
 * Symbol: func_0C60A8
 * Name: FinishCardOperation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AB0 while waiting. A nonzero result opens 0x1AAF and enters state
 *   30, while zero clears the pending flag and leaves the menu state.
 * Evidence: func_12BC40 reads the result after func_12BB90 clears. Only the zero path
 *   calls func_019C98 with the value from func_026C48.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C6E30
 */
extern unsigned char D_001EA9C8;
extern unsigned char D_001D921C;

extern int func_12BB90(int a);
extern int func_12B448(int id);
extern void func_0D4200(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D4238(int a);
extern int func_12BC40(void);
extern int func_0D46F0(int a, int b, int c);
extern int func_12BCB0(void);
extern void func_12BF50(void);
extern void func_12E678(int *p, int a);
extern void func_12BFA8(int a);
extern void func_027140(void);
extern int func_12C118(int a, int unused);
extern int func_12BD28(void);
extern void func_0269F8(void);
extern int func_026C48(void);
extern int func_019C98(int a, int b);
extern void func_12E6A8(int *p);

void func_0C60A8(int *p)
{
    if (func_12BB90(1) != 0) {
        func_0D4200(0, (const char *)(func_12B448(0x1AB0)), 0, 0);
        func_0D4238(4);
    } else if (func_12BC40() != 0) {
        func_0D46F0(2, 0x1AAF, 0x164B);
        func_12BCB0();
        func_12BF50();
        D_001EA9C8 = 1;
        func_12E678(p, 0x1E);
        func_12BFA8(1);
    } else {
        func_027140();
        func_12C118(0, 1);
        D_001D921C = 0;
        func_12BD28();
        func_0269F8();
        func_019C98(func_026C48(), 0);
        func_12BFA8(1);
        func_12E6A8(p);
    }
}
