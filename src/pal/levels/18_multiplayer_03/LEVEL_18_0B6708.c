/* RAC5 role
 * Symbol: func_0B6708
 * Name: RouteCardStatus
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AA2 while the card is busy. Once ready, uses the result and menu
 *   mode to choose the next state or show 0x1AA4 with choice 0x164B.
 * Evidence: func_10E728 gates the result from func_10E7D8. D_001B00A8 selects between
 *   states 18 and 30 for a nonzero result.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B7400
 */
extern unsigned char D_001B00A8;
extern unsigned char D_001B00C0;
extern unsigned char D_001B00C8;
extern int func_10E728(int a);
extern int func_10DFE0(int a);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5658(int a);
extern int func_10E7D8(void);
extern int func_10F208(void);
extern int func_10E8A8(void);
extern int func_0C6130(void);
extern void func_110A60(int *p, int a1);
extern void func_10EA48(int value);
extern void func_110A90(char *record);
extern void func_10EA20(void);
extern int func_10E848(void);
extern int func_0C5B10(int key, int state, int arg);

void func_0B6708(int *self)
{
    if (func_10E728(1) != 0) {
        func_0C5620(0, (const char *)(func_10DFE0(0x1AA2)), 0, 0);
        func_0C5658(4);
        return;
    }
    if (func_10E7D8() == 0) {
        if (func_10F208() != 0) {
            D_001B00C8 = 0;
            func_10E8A8();
            func_0C6130();
        }
        if (D_001B00A8 != 0) {
            func_110A60(self, 0x1F);
        }
    } else if (D_001B00A8 != 0) {
        func_10EA20();
        func_10E848();
        func_110A60(self, 0x12);
        return;
    } else {
        func_0C5B10(2, 0x1AA4, 0x164B);
        D_001B00C0 = 1;
        func_10EA20();
        func_10E848();
        func_110A60(self, 0x1E);
        func_10EA48(1);
        return;
    }
    func_10EA48(1);
    if (D_001B00A8 == 0) {
        func_110A90((char *)self);
    }
}
