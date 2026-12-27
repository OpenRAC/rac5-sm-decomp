/* RAC5 role
 * Symbol: func_0C5D70
 * Name: RouteCardStatus
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AA2 while the card is busy. Once ready, uses the result and menu
 *   mode to choose the next state or show 0x1AA4 with choice 0x164B.
 * Evidence: func_12BB90 gates the result from func_12BC40. D_001EA9B0 selects between
 *   states 18 and 30 for a nonzero result.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C6AF8
 */
extern unsigned char D_001EA9B0;
extern unsigned char D_001EA9C8;
extern unsigned char D_001EA9D0;
extern int func_12BB90(int a);
extern int func_12B448(int a);
extern void func_0D4200(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D4238(int a);
extern int func_12BC40(void);
extern int func_12C780(void);
extern int func_12BD28(void);
extern int func_0D4D10(void);
extern void func_12E678(int *p, int a1);
extern void func_12BFA8(int value);
extern void func_12E6A8(char *record);
extern void func_12BF50(void);
extern int func_12BCB0(void);
extern int func_0D46F0(int key, int state, int arg);

void func_0C5D70(int *self)
{
    if (func_12BB90(1) != 0) {
        func_0D4200(0, (const char *)(func_12B448(0x1AA2)), 0, 0);
        func_0D4238(4);
        return;
    }
    if (func_12BC40() == 0) {
        if (func_12C780() != 0) {
            D_001EA9D0 = 0;
            func_12BD28();
            func_0D4D10();
        }
        if (D_001EA9B0 != 0) {
            func_12E678(self, 0x1F);
        }
    } else if (D_001EA9B0 != 0) {
        func_12BF50();
        func_12BCB0();
        func_12E678(self, 0x12);
        return;
    } else {
        func_0D46F0(2, 0x1AA4, 0x164B);
        D_001EA9C8 = 1;
        func_12BF50();
        func_12BCB0();
        func_12E678(self, 0x1E);
        func_12BFA8(1);
        return;
    }
    func_12BFA8(1);
    if (D_001EA9B0 == 0) {
        func_12E6A8((char *)self);
    }
}
