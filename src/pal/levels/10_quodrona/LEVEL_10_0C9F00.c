/* RAC5 role
 * Symbol: func_0C9F00
 * Name: RouteCardStatus
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AA2 while the card is busy. Once ready, uses the result and menu
 *   mode to choose the next state or show 0x1AA4 with choice 0x164B.
 * Evidence: func_130A58 gates the result from func_130B08. D_00209BB0 selects between
 *   states 18 and 30 for a nonzero result.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0CAC88
 */
extern unsigned char D_00209BB0;
extern unsigned char D_00209BC8;
extern unsigned char D_00209BD0;
extern int func_130A58(int a);
extern int func_130310(int a);
extern void func_0D8390(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D83C8(int a);
extern int func_130B08(void);
extern int func_131668(void);
extern int func_130BF0(void);
extern int func_0D8EA0(void);
extern void func_133560(int *p, int a1);
extern void func_130E70(int value);
extern void func_133590(char *record);
extern void func_130E18(void);
extern int func_130B78(void);
extern int func_0D8880(int key, int state, int arg);

void func_0C9F00(int *self)
{
    if (func_130A58(1) != 0) {
        func_0D8390(0, (const char *)(func_130310(0x1AA2)), 0, 0);
        func_0D83C8(4);
        return;
    }
    if (func_130B08() == 0) {
        if (func_131668() != 0) {
            D_00209BD0 = 0;
            func_130BF0();
            func_0D8EA0();
        }
        if (D_00209BB0 != 0) {
            func_133560(self, 0x1F);
        }
    } else if (D_00209BB0 != 0) {
        func_130E18();
        func_130B78();
        func_133560(self, 0x12);
        return;
    } else {
        func_0D8880(2, 0x1AA4, 0x164B);
        D_00209BC8 = 1;
        func_130E18();
        func_130B78();
        func_133560(self, 0x1E);
        func_130E70(1);
        return;
    }
    func_130E70(1);
    if (D_00209BB0 == 0) {
        func_133590((char *)self);
    }
}
