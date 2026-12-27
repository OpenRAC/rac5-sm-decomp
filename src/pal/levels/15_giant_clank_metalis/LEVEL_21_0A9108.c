/* RAC5 role
 * Symbol: func_0A9108
 * Name: RouteCardStatus
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AA2 while the card is busy. Once ready, uses the result and menu
 *   mode to choose the next state or show 0x1AA4 with choice 0x164B.
 * Evidence: func_0F1AC0 gates the result from func_0F1B70. D_00155830 selects between
 *   states 18 and 30 for a nonzero result.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0A9DE0
 */
extern unsigned char D_00155830;
extern unsigned char D_00155848;
extern unsigned char D_00155850;
extern int func_0F1AC0(int a);
extern int func_0F1378(int a);
extern void func_0B7590(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B75C8(int a);
extern int func_0F1B70(void);
extern int func_0F26B0(void);
extern int func_0F1C58(void);
extern int func_0B80A0(void);
extern void func_0F45A8(int *p, int a1);
extern void func_0F1ED8(int value);
extern void func_0F45D8(char *record);
extern void func_0F1E80(void);
extern int func_0F1BE0(void);
extern int func_0B7A80(int key, int state, int arg);

void func_0A9108(int *self)
{
    if (func_0F1AC0(1) != 0) {
        func_0B7590(0, (const char *)(func_0F1378(0x1AA2)), 0, 0);
        func_0B75C8(4);
        return;
    }
    if (func_0F1B70() == 0) {
        if (func_0F26B0() != 0) {
            D_00155850 = 0;
            func_0F1C58();
            func_0B80A0();
        }
        if (D_00155830 != 0) {
            func_0F45A8(self, 0x1F);
        }
    } else if (D_00155830 != 0) {
        func_0F1E80();
        func_0F1BE0();
        func_0F45A8(self, 0x12);
        return;
    } else {
        func_0B7A80(2, 0x1AA4, 0x164B);
        D_00155848 = 1;
        func_0F1E80();
        func_0F1BE0();
        func_0F45A8(self, 0x1E);
        func_0F1ED8(1);
        return;
    }
    func_0F1ED8(1);
    if (D_00155830 == 0) {
        func_0F45D8((char *)self);
    }
}
