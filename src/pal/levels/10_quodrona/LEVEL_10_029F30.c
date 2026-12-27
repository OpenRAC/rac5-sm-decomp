/* RAC5 role
 * Symbol: func_029F30
 * Name: HandleHardcorePrompts
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Poll the no-save warning and the hardcore defeat notice. Accepting either
 *   resets progress and requests a restart. Declining the warning clears the mode flag.
 * Evidence: Text 0x1721 offers Yes and No (0x173B and 0x164A). Text 0x1723 explains the
 *   restart with button 0x15E8. Both accept paths call func_019F28.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x02A028
 */
struct Game {
    char pad_00[0x1940];
    unsigned int flags_1940;
    char pad_1944[0x1C64 - 0x1944];
    int w_1C64;
};

extern unsigned char D_001FD498;
extern unsigned char D_001FD499;
extern struct Game *D_001FCFAC;
extern unsigned char D_001F841C;

extern int func_02A1C8(int a);
extern void func_02A288(void);
extern int func_130310(int id);
extern void func_0D8390(int mode, const char *text, const char *first_option, const char *second_option);
extern int func_0D7E98(void);
extern void func_028230(void);
extern int func_130BF0(void);
extern int func_019F28(int a, int b);

void func_029F30(void)
{
    int r;

    if (func_02A1C8(7) != 0) {
        func_02A288();
    }
    if (D_001FD498 != 0) {
        int a;
        int b;
        int c;

        a = func_130310(0x1721);
        b = func_130310(0x173B);
        c = func_130310(0x164A);
        func_0D8390(3, (const char *)a, (const char *)b, (const char *)c);
        r = func_0D7E98();
        if (r == 1) {
            D_001FD498 = 0;
            func_028230();
            D_001FCFAC->w_1C64 = 0;
            func_130BF0();
            D_001F841C = 0;
            func_019F28(1, 1);
        } else if (r == 2) {
            D_001FCFAC->flags_1940 &= ~0x800;
            D_001FD498 = 0;
        }
    } else if (D_001FD499 != 0) {
        int a;
        int b;

        a = func_130310(0x1723);
        b = func_130310(0x15E8);
        func_0D8390(1, (const char *)a, (const char *)b, 0);
        r = func_0D7E98();
        if (r == 1) {
            D_001FD499 = 0;
            func_028230();
            D_001FCFAC->w_1C64 = 0;
            func_130BF0();
            D_001F841C = 0;
            func_019F28(1, 1);
        }
    }
}
