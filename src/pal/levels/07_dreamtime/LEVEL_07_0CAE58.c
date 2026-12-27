/* RAC5 role
 * Symbol: func_0CAE58
 * Name: FinishCardOperation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AB0 while waiting. A nonzero result opens 0x1AAF and enters state
 *   30, while zero clears the pending flag and leaves the menu state.
 * Evidence: func_135CA8 reads the result after func_135BF8 clears. Only the zero path
 *   calls func_01AF68 with the value from func_027FA0.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CBBE0
 */
extern unsigned char D_00214EC8;
extern unsigned char D_0020371C;

extern int func_135BF8(int a);
extern int func_1354B0(int id);
extern void func_0D8FB0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D8FE8(int a);
extern int func_135CA8(void);
extern int func_0D94A0(int a, int b, int c);
extern int func_135D18(void);
extern void func_135FB8(void);
extern void func_1386E0(int *p, int a);
extern void func_136010(int a);
extern void func_028498(void);
extern int func_136180(int a, int unused);
extern int func_135D90(void);
extern void func_027D50(void);
extern int func_027FA0(void);
extern int func_01AF68(int a, int b);
extern void func_138710(int *p);

void func_0CAE58(int *p)
{
    if (func_135BF8(1) != 0) {
        func_0D8FB0(0, (const char *)(func_1354B0(0x1AB0)), 0, 0);
        func_0D8FE8(4);
    } else if (func_135CA8() != 0) {
        func_0D94A0(2, 0x1AAF, 0x164B);
        func_135D18();
        func_135FB8();
        D_00214EC8 = 1;
        func_1386E0(p, 0x1E);
        func_136010(1);
    } else {
        func_028498();
        func_136180(0, 1);
        D_0020371C = 0;
        func_135D90();
        func_027D50();
        func_01AF68(func_027FA0(), 0);
        func_136010(1);
        func_138710(p);
    }
}
