/* RAC5 role
 * Symbol: func_0C7068
 * Name: RouteCardStatus
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AA2 while the card is busy. Once ready, uses the result and menu
 *   mode to choose the next state or show 0x1AA4 with choice 0x164B.
 * Evidence: func_12E570 gates the result from func_12E620. D_001EFF30 selects between
 *   states 18 and 30 for a nonzero result.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C7DE0
 */
extern unsigned char D_001EFF30;
extern unsigned char D_001EFF48;
extern unsigned char D_001EFF50;
extern int func_12E570(int a);
extern int func_12DE28(int a);
extern void func_0D54F8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D5530(int a);
extern int func_12E620(void);
extern int func_12F160(void);
extern int func_12E708(void);
extern int func_0D6008(void);
extern void func_131058(int *p, int a1);
extern void func_12E988(int value);
extern void func_131088(char *record);
extern void func_12E930(void);
extern int func_12E690(void);
extern int func_0D59E8(int key, int state, int arg);

void func_0C7068(int *self)
{
    if (func_12E570(1) != 0) {
        func_0D54F8(0, (const char *)(func_12DE28(0x1AA2)), 0, 0);
        func_0D5530(4);
        return;
    }
    if (func_12E620() == 0) {
        if (func_12F160() != 0) {
            D_001EFF50 = 0;
            func_12E708();
            func_0D6008();
        }
        if (D_001EFF30 != 0) {
            func_131058(self, 0x1F);
        }
    } else if (D_001EFF30 != 0) {
        func_12E930();
        func_12E690();
        func_131058(self, 0x12);
        return;
    } else {
        func_0D59E8(2, 0x1AA4, 0x164B);
        D_001EFF48 = 1;
        func_12E930();
        func_12E690();
        func_131058(self, 0x1E);
        func_12E988(1);
        return;
    }
    func_12E988(1);
    if (D_001EFF30 == 0) {
        func_131088((char *)self);
    }
}
