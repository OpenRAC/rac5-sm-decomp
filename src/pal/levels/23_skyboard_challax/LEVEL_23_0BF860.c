/* RAC5 role
 * Symbol: func_0BF860
 * Name: RouteCardStatus
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows 0x1AA2 while the card is busy. Once ready, uses the result and menu
 *   mode to choose the next state or show 0x1AA4 with choice 0x164B.
 * Evidence: func_124370 gates the result from func_124420. D_001D3FB0 selects between
 *   states 18 and 30 for a nonzero result.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0C0578
 */
extern unsigned char D_001D3FB0;
extern unsigned char D_001D3FC8;
extern unsigned char D_001D3FD0;
extern int func_124370(int a);
extern int func_123C28(int a);
extern void func_0CDD80(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0CDDB8(int a);
extern int func_124420(void);
extern int func_124F60(void);
extern int func_124508(void);
extern int func_0CE890(void);
extern void func_126E58(int *p, int a1);
extern void func_124788(int value);
extern void func_126E88(char *record);
extern void func_124730(void);
extern int func_124490(void);
extern int func_0CE270(int key, int state, int arg);

void func_0BF860(int *self)
{
    if (func_124370(1) != 0) {
        func_0CDD80(0, (const char *)(func_123C28(0x1AA2)), 0, 0);
        func_0CDDB8(4);
        return;
    }
    if (func_124420() == 0) {
        if (func_124F60() != 0) {
            D_001D3FD0 = 0;
            func_124508();
            func_0CE890();
        }
        if (D_001D3FB0 != 0) {
            func_126E58(self, 0x1F);
        }
    } else if (D_001D3FB0 != 0) {
        func_124730();
        func_124490();
        func_126E58(self, 0x12);
        return;
    } else {
        func_0CE270(2, 0x1AA4, 0x164B);
        D_001D3FC8 = 1;
        func_124730();
        func_124490();
        func_126E58(self, 0x1E);
        func_124788(1);
        return;
    }
    func_124788(1);
    if (D_001D3FB0 == 0) {
        func_126E88((char *)self);
    }
}
