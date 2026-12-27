/* RAC5 role
 * Symbol: func_0D3D20
 * Name: FinishCardOperation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AB0 while waiting. A nonzero result opens 0x1AAF and enters state
 *   30, while zero clears the pending flag and leaves the menu state.
 * Evidence: func_1441E0 reads the result after func_144130 clears. Only the zero path
 *   calls func_01B220 with the value from func_028268.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D4AA8
 */
extern unsigned char D_00249A88;
extern unsigned char D_00237F9C;

extern int func_144130(int a);
extern int func_1439E8(int id);
extern void func_0E1F10(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0E1F48(int a);
extern int func_1441E0(void);
extern int func_0E2410(int a, int b, int c);
extern int func_144250(void);
extern void func_1444F0(void);
extern void func_146C18(int *p, int a);
extern void func_144548(int a);
extern void func_028760(void);
extern int func_1446B8(int a, int unused);
extern int func_1442C8(void);
extern void func_028018(void);
extern int func_028268(void);
extern int func_01B220(int a, int b);
extern void func_146C48(int *p);

void func_0D3D20(int *p)
{
    if (func_144130(1) != 0) {
        func_0E1F10(0, (const char *)(func_1439E8(0x1AB0)), 0, 0);
        func_0E1F48(4);
    } else if (func_1441E0() != 0) {
        func_0E2410(2, 0x1AAF, 0x164B);
        func_144250();
        func_1444F0();
        D_00249A88 = 1;
        func_146C18(p, 0x1E);
        func_144548(1);
    } else {
        func_028760();
        func_1446B8(0, 1);
        D_00237F9C = 0;
        func_1442C8();
        func_028018();
        func_01B220(func_028268(), 0);
        func_144548(1);
        func_146C48(p);
    }
}
