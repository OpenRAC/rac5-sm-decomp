/* RAC5 role
 * Symbol: func_0B6C70
 * Name: RouteCardStatus
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AA2 while the card is busy. Once ready, uses the result and menu
 *   mode to choose the next state or show 0x1AA4 with choice 0x164B.
 * Evidence: func_10EFF0 gates the result from func_10F0A0. D_001A2228 selects between
 *   states 18 and 30 for a nonzero result.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B7968
 */
extern unsigned char D_001A2228;
extern unsigned char D_001A2240;
extern unsigned char D_001A2248;
extern int func_10EFF0(int a);
extern int func_10E8A8(int a);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5BC0(int a);
extern int func_10F0A0(void);
extern int func_10FAD0(void);
extern int func_10F170(void);
extern int func_0C6698(void);
extern void func_111328(int *p, int a1);
extern void func_10F310(int value);
extern void func_111358(char *record);
extern void func_10F2E8(void);
extern int func_10F110(void);
extern int func_0C6078(int key, int state, int arg);

void func_0B6C70(int *self)
{
    if (func_10EFF0(1) != 0) {
        func_0C5B88(0, (const char *)(func_10E8A8(0x1AA2)), 0, 0);
        func_0C5BC0(4);
        return;
    }
    if (func_10F0A0() == 0) {
        if (func_10FAD0() != 0) {
            D_001A2248 = 0;
            func_10F170();
            func_0C6698();
        }
        if (D_001A2228 != 0) {
            func_111328(self, 0x1F);
        }
    } else if (D_001A2228 != 0) {
        func_10F2E8();
        func_10F110();
        func_111328(self, 0x12);
        return;
    } else {
        func_0C6078(2, 0x1AA4, 0x164B);
        D_001A2240 = 1;
        func_10F2E8();
        func_10F110();
        func_111328(self, 0x1E);
        func_10F310(1);
        return;
    }
    func_10F310(1);
    if (D_001A2228 == 0) {
        func_111358((char *)self);
    }
}
