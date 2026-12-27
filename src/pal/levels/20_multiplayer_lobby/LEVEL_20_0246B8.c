/* RAC5 role
 * Symbol: func_0246B8
 * Name: HandleHardcorePrompts
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Poll the no-save warning and the hardcore defeat notice. Accepting either
 *   resets progress and requests a restart. Declining the warning clears the mode flag.
 * Evidence: Text 0x1721 offers Yes and No (0x173B and 0x164A). Text 0x1723 explains the
 *   restart with button 0x15E8. Both accept paths call func_0169D0.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x024720
 */
struct Game {
    char pad_00[0x1940];
    unsigned int flags_1940;
    char pad_1944[0x1C64 - 0x1944];
    int w_1C64;
};

extern unsigned char D_001046A8;
extern unsigned char D_001046A9;
extern struct Game *D_00104194;
extern unsigned char D_000FD58C;

extern int func_024940(int a);
extern void func_024A00(void);
extern int func_0E2118(int id);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern int func_0B0680(void);
extern void func_022D30(void);
extern int func_0E29E0(void);
extern int func_0169D0(int a, int b);

void func_0246B8(void)
{
    int r;

    if (func_024940(7) != 0) {
        func_024A00();
    }
    if (D_001046A8 != 0) {
        int a;
        int b;
        int c;

        a = func_0E2118(0x1721);
        b = func_0E2118(0x173B);
        c = func_0E2118(0x164A);
        func_0B0B78(3, (const char *)a, (const char *)b, (const char *)c);
        r = func_0B0680();
        if (r == 1) {
            D_001046A8 = 0;
            func_022D30();
            D_00104194->w_1C64 = 0;
            func_0E29E0();
            D_000FD58C = 0;
            func_0169D0(1, 1);
        } else if (r == 2) {
            D_00104194->flags_1940 &= ~0x800;
            D_001046A8 = 0;
        }
    } else if (D_001046A9 != 0) {
        int a;
        int b;

        a = func_0E2118(0x1723);
        b = func_0E2118(0x15E8);
        func_0B0B78(1, (const char *)a, (const char *)b, 0);
        r = func_0B0680();
        if (r == 1) {
            D_001046A9 = 0;
            func_022D30();
            D_00104194->w_1C64 = 0;
            func_0E29E0();
            D_000FD58C = 0;
            func_0169D0(1, 1);
        }
    }
}
