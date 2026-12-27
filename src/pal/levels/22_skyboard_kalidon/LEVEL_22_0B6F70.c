/* RAC5 role
 * Symbol: func_0B6F70
 * Name: RouteCardStatus
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AA2 while the card is busy. Once ready, uses the result and menu
 *   mode to choose the next state or show 0x1AA4 with choice 0x164B.
 * Evidence: func_10A0C8 gates the result from func_10A178. D_0015FF30 selects between
 *   states 18 and 30 for a nonzero result.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B7C88
 */
extern unsigned char D_0015FF30;
extern unsigned char D_0015FF48;
extern unsigned char D_0015FF50;
extern int func_10A0C8(int a);
extern int func_109980(int a);
extern void func_0C5490(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C54C8(int a);
extern int func_10A178(void);
extern int func_10ACB8(void);
extern int func_10A260(void);
extern int func_0C5FA0(void);
extern void func_10CBB0(int *p, int a1);
extern void func_10A4E0(int value);
extern void func_10CBE0(char *record);
extern void func_10A488(void);
extern int func_10A1E8(void);
extern int func_0C5980(int key, int state, int arg);

void func_0B6F70(int *self)
{
    if (func_10A0C8(1) != 0) {
        func_0C5490(0, (const char *)(func_109980(0x1AA2)), 0, 0);
        func_0C54C8(4);
        return;
    }
    if (func_10A178() == 0) {
        if (func_10ACB8() != 0) {
            D_0015FF50 = 0;
            func_10A260();
            func_0C5FA0();
        }
        if (D_0015FF30 != 0) {
            func_10CBB0(self, 0x1F);
        }
    } else if (D_0015FF30 != 0) {
        func_10A488();
        func_10A1E8();
        func_10CBB0(self, 0x12);
        return;
    } else {
        func_0C5980(2, 0x1AA4, 0x164B);
        D_0015FF48 = 1;
        func_10A488();
        func_10A1E8();
        func_10CBB0(self, 0x1E);
        func_10A4E0(1);
        return;
    }
    func_10A4E0(1);
    if (D_0015FF30 == 0) {
        func_10CBE0((char *)self);
    }
}
