/* RAC5 role
 * Symbol: func_0C26C0
 * Name: FinishCardOperation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AB0 while waiting. A nonzero result opens 0x1AAF and enters state
 *   30, while zero clears the pending flag and leaves the menu state.
 * Evidence: func_1287A8 reads the result after func_1286F8 clears. Only the zero path
 *   calls func_018E98 with the value from func_025570.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C33E8
 */
extern unsigned char D_001D1848;
extern unsigned char D_001C009C;

extern int func_1286F8(int a);
extern int func_127FB0(int id);
extern void func_0D08A8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D08E0(int a);
extern int func_1287A8(void);
extern int func_0D0DA8(int a, int b, int c);
extern int func_128818(void);
extern void func_128AB8(void);
extern void func_12B1E0(int *p, int a);
extern void func_128B10(int a);
extern void func_025998(void);
extern int func_128C80(int a, int unused);
extern int func_128890(void);
extern void func_025320(void);
extern int func_025570(void);
extern int func_018E98(int a, int b);
extern void func_12B210(int *p);

void func_0C26C0(int *p)
{
    if (func_1286F8(1) != 0) {
        func_0D08A8(0, (const char *)(func_127FB0(0x1AB0)), 0, 0);
        func_0D08E0(4);
    } else if (func_1287A8() != 0) {
        func_0D0DA8(2, 0x1AAF, 0x164B);
        func_128818();
        func_128AB8();
        D_001D1848 = 1;
        func_12B1E0(p, 0x1E);
        func_128B10(1);
    } else {
        func_025998();
        func_128C80(0, 1);
        D_001C009C = 0;
        func_128890();
        func_025320();
        func_018E98(func_025570(), 0);
        func_128B10(1);
        func_12B210(p);
    }
}
