/* RAC5 role
 * Symbol: func_0C2388
 * Name: RouteCardStatus
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AA2 while the card is busy. Once ready, uses the result and menu
 *   mode to choose the next state or show 0x1AA4 with choice 0x164B.
 * Evidence: func_1286F8 gates the result from func_1287A8. D_001D1830 selects between
 *   states 18 and 30 for a nonzero result.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C30B0
 */
extern unsigned char D_001D1830;
extern unsigned char D_001D1848;
extern unsigned char D_001D1850;
extern int func_1286F8(int a);
extern int func_127FB0(int a);
extern void func_0D08A8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D08E0(int a);
extern int func_1287A8(void);
extern int func_1292E8(void);
extern int func_128890(void);
extern int func_0D13C8(void);
extern void func_12B1E0(int *p, int a1);
extern void func_128B10(int value);
extern void func_12B210(char *record);
extern void func_128AB8(void);
extern int func_128818(void);
extern int func_0D0DA8(int key, int state, int arg);

void func_0C2388(int *self)
{
    if (func_1286F8(1) != 0) {
        func_0D08A8(0, (const char *)(func_127FB0(0x1AA2)), 0, 0);
        func_0D08E0(4);
        return;
    }
    if (func_1287A8() == 0) {
        if (func_1292E8() != 0) {
            D_001D1850 = 0;
            func_128890();
            func_0D13C8();
        }
        if (D_001D1830 != 0) {
            func_12B1E0(self, 0x1F);
        }
    } else if (D_001D1830 != 0) {
        func_128AB8();
        func_128818();
        func_12B1E0(self, 0x12);
        return;
    } else {
        func_0D0DA8(2, 0x1AA4, 0x164B);
        D_001D1848 = 1;
        func_128AB8();
        func_128818();
        func_12B1E0(self, 0x1E);
        func_128B10(1);
        return;
    }
    func_128B10(1);
    if (D_001D1830 == 0) {
        func_12B210((char *)self);
    }
}
