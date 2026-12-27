/* RAC5 role
 * Symbol: func_0C33C0
 * Name: RouteCardStatus
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AA2 while the card is busy. Once ready, uses the result and menu
 *   mode to choose the next state or show 0x1AA4 with choice 0x164B.
 * Evidence: func_1292C8 gates the result from func_129378. D_001EFAB0 selects between
 *   states 18 and 30 for a nonzero result.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C4138
 */
extern unsigned char D_001EFAB0;
extern unsigned char D_001EFAC8;
extern unsigned char D_001EFAD0;
extern int func_1292C8(int a);
extern int func_128B80(int a);
extern void func_0D1850(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D1888(int a);
extern int func_129378(void);
extern int func_129EB8(void);
extern int func_129460(void);
extern int func_0D2360(void);
extern void func_12BDB0(int *p, int a1);
extern void func_1296E0(int value);
extern void func_12BDE0(char *record);
extern void func_129688(void);
extern int func_1293E8(void);
extern int func_0D1D40(int key, int state, int arg);

void func_0C33C0(int *self)
{
    if (func_1292C8(1) != 0) {
        func_0D1850(0, (const char *)(func_128B80(0x1AA2)), 0, 0);
        func_0D1888(4);
        return;
    }
    if (func_129378() == 0) {
        if (func_129EB8() != 0) {
            D_001EFAD0 = 0;
            func_129460();
            func_0D2360();
        }
        if (D_001EFAB0 != 0) {
            func_12BDB0(self, 0x1F);
        }
    } else if (D_001EFAB0 != 0) {
        func_129688();
        func_1293E8();
        func_12BDB0(self, 0x12);
        return;
    } else {
        func_0D1D40(2, 0x1AA4, 0x164B);
        D_001EFAC8 = 1;
        func_129688();
        func_1293E8();
        func_12BDB0(self, 0x1E);
        func_1296E0(1);
        return;
    }
    func_1296E0(1);
    if (D_001EFAB0 == 0) {
        func_12BDE0((char *)self);
    }
}
