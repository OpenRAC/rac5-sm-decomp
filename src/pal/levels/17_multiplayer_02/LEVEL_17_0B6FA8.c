/* RAC5 role
 * Symbol: func_0B6FA8
 * Name: FinishCardOperation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AB0 while waiting. A nonzero result opens 0x1AAF and enters state
 *   30, while zero clears the pending flag and leaves the menu state.
 * Evidence: func_10F0A0 reads the result after func_10EFF0 clears. Only the zero path
 *   calls func_018598 with the value from func_0252E0.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B7CA0
 */
extern unsigned char D_001A2240;
extern unsigned char D_0018E4A4;

extern int func_10EFF0(int a);
extern int func_10E8A8(int id);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5BC0(int a);
extern int func_10F0A0(void);
extern int func_0C6078(int a, int b, int c);
extern int func_10F110(void);
extern void func_10F2E8(void);
extern void func_111328(int *p, int a);
extern void func_10F310(int a);
extern void func_0256A0(void);
extern int func_10F3D0(int a, int unused);
extern int func_10F170(void);
extern void func_025090(void);
extern int func_0252E0(void);
extern int func_018598(int a, int b);
extern void func_111358(int *p);

void func_0B6FA8(int *p)
{
    if (func_10EFF0(1) != 0) {
        func_0C5B88(0, (const char *)(func_10E8A8(0x1AB0)), 0, 0);
        func_0C5BC0(4);
    } else if (func_10F0A0() != 0) {
        func_0C6078(2, 0x1AAF, 0x164B);
        func_10F110();
        func_10F2E8();
        D_001A2240 = 1;
        func_111328(p, 0x1E);
        func_10F310(1);
    } else {
        func_0256A0();
        func_10F3D0(0, 1);
        D_0018E4A4 = 0;
        func_10F170();
        func_025090();
        func_018598(func_0252E0(), 0);
        func_10F310(1);
        func_111358(p);
    }
}
