/* RAC5 role
 * Symbol: func_0C8DF8
 * Name: FinishCardOperation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AB0 while waiting. A nonzero result opens 0x1AAF and enters state
 *   30, while zero clears the pending flag and leaves the menu state.
 * Evidence: func_132CA8 reads the result after func_132BF8 clears. Only the zero path
 *   calls func_01A8A8 with the value from func_027C40.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C9B80
 */
extern unsigned char D_00200BC8;
extern unsigned char D_001EF41C;

extern int func_132BF8(int a);
extern int func_1324B0(int id);
extern void func_0D6F50(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D6F88(int a);
extern int func_132CA8(void);
extern int func_0D7440(int a, int b, int c);
extern int func_132D18(void);
extern void func_132FB8(void);
extern void func_1356E0(int *p, int a);
extern void func_133010(int a);
extern void func_028138(void);
extern int func_133180(int a, int unused);
extern int func_132D90(void);
extern void func_0279F0(void);
extern int func_027C40(void);
extern int func_01A8A8(int a, int b);
extern void func_135710(int *p);

void func_0C8DF8(int *p)
{
    if (func_132BF8(1) != 0) {
        func_0D6F50(0, (const char *)(func_1324B0(0x1AB0)), 0, 0);
        func_0D6F88(4);
    } else if (func_132CA8() != 0) {
        func_0D7440(2, 0x1AAF, 0x164B);
        func_132D18();
        func_132FB8();
        D_00200BC8 = 1;
        func_1356E0(p, 0x1E);
        func_133010(1);
    } else {
        func_028138();
        func_133180(0, 1);
        D_001EF41C = 0;
        func_132D90();
        func_0279F0();
        func_01A8A8(func_027C40(), 0);
        func_133010(1);
        func_135710(p);
    }
}
