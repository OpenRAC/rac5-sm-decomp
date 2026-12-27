/* RAC5 role
 * Symbol: func_0C88A8
 * Name: RouteCardStatus
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AA2 while the card is busy. Once ready, uses the result and menu
 *   mode to choose the next state or show 0x1AA4 with choice 0x164B.
 * Evidence: func_130FC0 gates the result from func_131070. D_00219230 selects between
 *   states 18 and 30 for a nonzero result.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C9630
 */
extern unsigned char D_00219230;
extern unsigned char D_00219248;
extern unsigned char D_00219250;
extern int func_130FC0(int a);
extern int func_130878(int a);
extern void func_0D6D38(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D6D70(int a);
extern int func_131070(void);
extern int func_131BB0(void);
extern int func_131158(void);
extern int func_0D7848(void);
extern void func_133AA8(int *p, int a1);
extern void func_1313D8(int value);
extern void func_133AD8(char *record);
extern void func_131380(void);
extern int func_1310E0(void);
extern int func_0D7228(int key, int state, int arg);

void func_0C88A8(int *self)
{
    if (func_130FC0(1) != 0) {
        func_0D6D38(0, (const char *)(func_130878(0x1AA2)), 0, 0);
        func_0D6D70(4);
        return;
    }
    if (func_131070() == 0) {
        if (func_131BB0() != 0) {
            D_00219250 = 0;
            func_131158();
            func_0D7848();
        }
        if (D_00219230 != 0) {
            func_133AA8(self, 0x1F);
        }
    } else if (D_00219230 != 0) {
        func_131380();
        func_1310E0();
        func_133AA8(self, 0x12);
        return;
    } else {
        func_0D7228(2, 0x1AA4, 0x164B);
        D_00219248 = 1;
        func_131380();
        func_1310E0();
        func_133AA8(self, 0x1E);
        func_1313D8(1);
        return;
    }
    func_1313D8(1);
    if (D_00219230 == 0) {
        func_133AD8((char *)self);
    }
}
