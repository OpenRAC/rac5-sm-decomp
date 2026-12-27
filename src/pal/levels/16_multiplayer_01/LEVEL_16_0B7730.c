/* RAC5 role
 * Symbol: func_0B7730
 * Name: RouteCardStatus
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AA2 while the card is busy. Once ready, uses the result and menu
 *   mode to choose the next state or show 0x1AA4 with choice 0x164B.
 * Evidence: func_10FA78 gates the result from func_10FB28. D_001AEC28 selects between
 *   states 18 and 30 for a nonzero result.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B8428
 */
extern unsigned char D_001AEC28;
extern unsigned char D_001AEC40;
extern unsigned char D_001AEC48;
extern int func_10FA78(int a);
extern int func_10F330(int a);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C6680(int a);
extern int func_10FB28(void);
extern int func_110558(void);
extern int func_10FBF8(void);
extern int func_0C7158(void);
extern void func_111DB0(int *p, int a1);
extern void func_10FD98(int value);
extern void func_111DE0(char *record);
extern void func_10FD70(void);
extern int func_10FB98(void);
extern int func_0C6B38(int key, int state, int arg);

void func_0B7730(int *self)
{
    if (func_10FA78(1) != 0) {
        func_0C6648(0, (const char *)(func_10F330(0x1AA2)), 0, 0);
        func_0C6680(4);
        return;
    }
    if (func_10FB28() == 0) {
        if (func_110558() != 0) {
            D_001AEC48 = 0;
            func_10FBF8();
            func_0C7158();
        }
        if (D_001AEC28 != 0) {
            func_111DB0(self, 0x1F);
        }
    } else if (D_001AEC28 != 0) {
        func_10FD70();
        func_10FB98();
        func_111DB0(self, 0x12);
        return;
    } else {
        func_0C6B38(2, 0x1AA4, 0x164B);
        D_001AEC40 = 1;
        func_10FD70();
        func_10FB98();
        func_111DB0(self, 0x1E);
        func_10FD98(1);
        return;
    }
    func_10FD98(1);
    if (D_001AEC28 == 0) {
        func_111DE0((char *)self);
    }
}
