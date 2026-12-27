/* RAC5 role
 * Symbol: func_0CE2D8
 * Name: RouteCardStatus
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AA2 while the card is busy. Once ready, uses the result and menu
 *   mode to choose the next state or show 0x1AA4 with choice 0x164B.
 * Evidence: func_13F078 gates the result from func_13F128. D_0021A070 selects between
 *   states 18 and 30 for a nonzero result.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CF060
 */
extern unsigned char D_0021A070;
extern unsigned char D_0021A088;
extern unsigned char D_0021A090;
extern int func_13F078(int a);
extern int func_13E930(int a);
extern void func_0DC800(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DC838(int a);
extern int func_13F128(void);
extern int func_13FC68(void);
extern int func_13F210(void);
extern int func_0DD320(void);
extern void func_141B60(int *p, int a1);
extern void func_13F490(int value);
extern void func_141B90(char *record);
extern void func_13F438(void);
extern int func_13F198(void);
extern int func_0DCD00(int key, int state, int arg);

void func_0CE2D8(int *self)
{
    if (func_13F078(1) != 0) {
        func_0DC800(0, (const char *)(func_13E930(0x1AA2)), 0, 0);
        func_0DC838(4);
        return;
    }
    if (func_13F128() == 0) {
        if (func_13FC68() != 0) {
            D_0021A090 = 0;
            func_13F210();
            func_0DD320();
        }
        if (D_0021A070 != 0) {
            func_141B60(self, 0x1F);
        }
    } else if (D_0021A070 != 0) {
        func_13F438();
        func_13F198();
        func_141B60(self, 0x12);
        return;
    } else {
        func_0DCD00(2, 0x1AA4, 0x164B);
        D_0021A088 = 1;
        func_13F438();
        func_13F198();
        func_141B60(self, 0x1E);
        func_13F490(1);
        return;
    }
    func_13F490(1);
    if (D_0021A070 == 0) {
        func_141B90((char *)self);
    }
}
