/* RAC5 role
 * Symbol: func_0CF3D0
 * Name: RouteCardStatus
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AA2 while the card is busy. Once ready, uses the result and menu
 *   mode to choose the next state or show 0x1AA4 with choice 0x164B.
 * Evidence: func_138FA8 gates the result from func_139058. D_00215B70 selects between
 *   states 18 and 30 for a nonzero result.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0D0158
 */
extern unsigned char D_00215B70;
extern unsigned char D_00215B88;
extern unsigned char D_00215B90;
extern int func_138FA8(int a);
extern int func_138860(int a);
extern void func_0DD8E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DD918(int a);
extern int func_139058(void);
extern int func_139B98(void);
extern int func_139140(void);
extern int func_0DE3F0(void);
extern void func_13BA90(int *p, int a1);
extern void func_1393C0(int value);
extern void func_13BAC0(char *record);
extern void func_139368(void);
extern int func_1390C8(void);
extern int func_0DDDD0(int key, int state, int arg);

void func_0CF3D0(int *self)
{
    if (func_138FA8(1) != 0) {
        func_0DD8E0(0, (const char *)(func_138860(0x1AA2)), 0, 0);
        func_0DD918(4);
        return;
    }
    if (func_139058() == 0) {
        if (func_139B98() != 0) {
            D_00215B90 = 0;
            func_139140();
            func_0DE3F0();
        }
        if (D_00215B70 != 0) {
            func_13BA90(self, 0x1F);
        }
    } else if (D_00215B70 != 0) {
        func_139368();
        func_1390C8();
        func_13BA90(self, 0x12);
        return;
    } else {
        func_0DDDD0(2, 0x1AA4, 0x164B);
        D_00215B88 = 1;
        func_139368();
        func_1390C8();
        func_13BA90(self, 0x1E);
        func_1393C0(1);
        return;
    }
    func_1393C0(1);
    if (D_00215B70 == 0) {
        func_13BAC0((char *)self);
    }
}
