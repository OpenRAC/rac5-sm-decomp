/* RAC5 role
 * Symbol: func_0B7008
 * Name: RouteCardStatus
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AA2 while the card is busy. Once ready, uses the result and menu
 *   mode to choose the next state or show 0x1AA4 with choice 0x164B.
 * Evidence: func_110118 gates the result from func_1101C8. D_001AFDA8 selects between
 *   states 18 and 30 for a nonzero result.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B7D00
 */
extern unsigned char D_001AFDA8;
extern unsigned char D_001AFDC0;
extern unsigned char D_001AFDC8;
extern int func_110118(int a);
extern int func_10F9D0(int a);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5F58(int a);
extern int func_1101C8(void);
extern int func_110BF8(void);
extern int func_110298(void);
extern int func_0C6A30(void);
extern void func_112450(int *p, int a1);
extern void func_110438(int value);
extern void func_112480(char *record);
extern void func_110410(void);
extern int func_110238(void);
extern int func_0C6410(int key, int state, int arg);

void func_0B7008(int *self)
{
    if (func_110118(1) != 0) {
        func_0C5F20(0, (const char *)(func_10F9D0(0x1AA2)), 0, 0);
        func_0C5F58(4);
        return;
    }
    if (func_1101C8() == 0) {
        if (func_110BF8() != 0) {
            D_001AFDC8 = 0;
            func_110298();
            func_0C6A30();
        }
        if (D_001AFDA8 != 0) {
            func_112450(self, 0x1F);
        }
    } else if (D_001AFDA8 != 0) {
        func_110410();
        func_110238();
        func_112450(self, 0x12);
        return;
    } else {
        func_0C6410(2, 0x1AA4, 0x164B);
        D_001AFDC0 = 1;
        func_110410();
        func_110238();
        func_112450(self, 0x1E);
        func_110438(1);
        return;
    }
    func_110438(1);
    if (D_001AFDA8 == 0) {
        func_112480((char *)self);
    }
}
