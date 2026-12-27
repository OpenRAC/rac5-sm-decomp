/* RAC5 role
 * Symbol: func_0C8AC0
 * Name: RouteCardStatus
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AA2 while the card is busy. Once ready, uses the result and menu
 *   mode to choose the next state or show 0x1AA4 with choice 0x164B.
 * Evidence: func_132BF8 gates the result from func_132CA8. D_00200BB0 selects between
 *   states 18 and 30 for a nonzero result.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C9848
 */
extern unsigned char D_00200BB0;
extern unsigned char D_00200BC8;
extern unsigned char D_00200BD0;
extern int func_132BF8(int a);
extern int func_1324B0(int a);
extern void func_0D6F50(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D6F88(int a);
extern int func_132CA8(void);
extern int func_1337E8(void);
extern int func_132D90(void);
extern int func_0D7A60(void);
extern void func_1356E0(int *p, int a1);
extern void func_133010(int value);
extern void func_135710(char *record);
extern void func_132FB8(void);
extern int func_132D18(void);
extern int func_0D7440(int key, int state, int arg);

void func_0C8AC0(int *self)
{
    if (func_132BF8(1) != 0) {
        func_0D6F50(0, (const char *)(func_1324B0(0x1AA2)), 0, 0);
        func_0D6F88(4);
        return;
    }
    if (func_132CA8() == 0) {
        if (func_1337E8() != 0) {
            D_00200BD0 = 0;
            func_132D90();
            func_0D7A60();
        }
        if (D_00200BB0 != 0) {
            func_1356E0(self, 0x1F);
        }
    } else if (D_00200BB0 != 0) {
        func_132FB8();
        func_132D18();
        func_1356E0(self, 0x12);
        return;
    } else {
        func_0D7440(2, 0x1AA4, 0x164B);
        D_00200BC8 = 1;
        func_132FB8();
        func_132D18();
        func_1356E0(self, 0x1E);
        func_133010(1);
        return;
    }
    func_133010(1);
    if (D_00200BB0 == 0) {
        func_135710((char *)self);
    }
}
