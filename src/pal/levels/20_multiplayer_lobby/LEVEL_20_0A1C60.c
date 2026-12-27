/* RAC5 role
 * Symbol: func_0A1C60
 * Name: RouteCardStatus
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AA2 while the card is busy. Once ready, uses the result and menu
 *   mode to choose the next state or show 0x1AA4 with choice 0x164B.
 * Evidence: func_0E2860 gates the result from func_0E2910. D_00111308 selects between
 *   states 18 and 30 for a nonzero result.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A28E8
 */
extern unsigned char D_00111308;
extern unsigned char D_00111320;
extern unsigned char D_00111328;
extern int func_0E2860(int a);
extern int func_0E2118(int a);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B0BB0(int a);
extern int func_0E2910(void);
extern int func_0E3340(void);
extern int func_0E29E0(void);
extern int func_0B1688(void);
extern void func_0E4B98(int *p, int a1);
extern void func_0E2B80(int value);
extern void func_0E4BC8(char *record);
extern void func_0E2B58(void);
extern int func_0E2980(void);
extern int func_0B1068(int key, int state, int arg);

void func_0A1C60(int *self)
{
    if (func_0E2860(1) != 0) {
        func_0B0B78(0, (const char *)(func_0E2118(0x1AA2)), 0, 0);
        func_0B0BB0(4);
        return;
    }
    if (func_0E2910() == 0) {
        if (func_0E3340() != 0) {
            D_00111328 = 0;
            func_0E29E0();
            func_0B1688();
        }
        if (D_00111308 != 0) {
            func_0E4B98(self, 0x1F);
        }
    } else if (D_00111308 != 0) {
        func_0E2B58();
        func_0E2980();
        func_0E4B98(self, 0x12);
        return;
    } else {
        func_0B1068(2, 0x1AA4, 0x164B);
        D_00111320 = 1;
        func_0E2B58();
        func_0E2980();
        func_0E4B98(self, 0x1E);
        func_0E2B80(1);
        return;
    }
    func_0E2B80(1);
    if (D_00111308 == 0) {
        func_0E4BC8((char *)self);
    }
}
