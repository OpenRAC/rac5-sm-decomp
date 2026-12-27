/* RAC5 role
 * Symbol: func_0D39E8
 * Name: RouteCardStatus
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AA2 while the card is busy. Once ready, uses the result and menu
 *   mode to choose the next state or show 0x1AA4 with choice 0x164B.
 * Evidence: func_144130 gates the result from func_1441E0. D_00249A70 selects between
 *   states 18 and 30 for a nonzero result.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D4770
 */
extern unsigned char D_00249A70;
extern unsigned char D_00249A88;
extern unsigned char D_00249A90;
extern int func_144130(int a);
extern int func_1439E8(int a);
extern void func_0E1F10(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0E1F48(int a);
extern int func_1441E0(void);
extern int func_144D20(void);
extern int func_1442C8(void);
extern int func_0E2A30(void);
extern void func_146C18(int *p, int a1);
extern void func_144548(int value);
extern void func_146C48(char *record);
extern void func_1444F0(void);
extern int func_144250(void);
extern int func_0E2410(int key, int state, int arg);

void func_0D39E8(int *self)
{
    if (func_144130(1) != 0) {
        func_0E1F10(0, (const char *)(func_1439E8(0x1AA2)), 0, 0);
        func_0E1F48(4);
        return;
    }
    if (func_1441E0() == 0) {
        if (func_144D20() != 0) {
            D_00249A90 = 0;
            func_1442C8();
            func_0E2A30();
        }
        if (D_00249A70 != 0) {
            func_146C18(self, 0x1F);
        }
    } else if (D_00249A70 != 0) {
        func_1444F0();
        func_144250();
        func_146C18(self, 0x12);
        return;
    } else {
        func_0E2410(2, 0x1AA4, 0x164B);
        D_00249A88 = 1;
        func_1444F0();
        func_144250();
        func_146C18(self, 0x1E);
        func_144548(1);
        return;
    }
    func_144548(1);
    if (D_00249A70 == 0) {
        func_146C48((char *)self);
    }
}
