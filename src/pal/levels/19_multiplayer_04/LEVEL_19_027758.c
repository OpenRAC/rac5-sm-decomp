/* RAC5 role
 * Symbol: func_027758
 * Name: HandleHardcorePrompts
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Poll the no-save warning and the hardcore defeat notice. Accepting either
 *   resets progress and requests a restart. Declining the warning clears the mode flag.
 * Evidence: Text 0x1721 offers Yes and No (0x173B and 0x164A). Text 0x1723 explains the
 *   restart with button 0x15E8. Both accept paths call func_018918.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x027820
 */
struct Game {
    char pad_00[0x1940];
    unsigned int flags_1940;
    char pad_1944[0x1C64 - 0x1944];
    int w_1C64;
};

extern unsigned char D_001A3148;
extern unsigned char D_001A3149;
extern struct Game *D_001A2C34;
extern unsigned char D_0019C024;

extern int func_0279E0(int a);
extern void func_027AA0(void);
extern int func_10F9D0(int id);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
extern int func_0C5A28(void);
extern void func_025DD0(void);
extern int func_110298(void);
extern int func_018918(int a, int b);

void func_027758(void)
{
    int r;

    if (func_0279E0(7) != 0) {
        func_027AA0();
    }
    if (D_001A3148 != 0) {
        int a;
        int b;
        int c;

        a = func_10F9D0(0x1721);
        b = func_10F9D0(0x173B);
        c = func_10F9D0(0x164A);
        func_0C5F20(3, (const char *)a, (const char *)b, (const char *)c);
        r = func_0C5A28();
        if (r == 1) {
            D_001A3148 = 0;
            func_025DD0();
            D_001A2C34->w_1C64 = 0;
            func_110298();
            D_0019C024 = 0;
            func_018918(1, 1);
        } else if (r == 2) {
            D_001A2C34->flags_1940 &= ~0x800;
            D_001A3148 = 0;
        }
    } else if (D_001A3149 != 0) {
        int a;
        int b;

        a = func_10F9D0(0x1723);
        b = func_10F9D0(0x15E8);
        func_0C5F20(1, (const char *)a, (const char *)b, 0);
        r = func_0C5A28();
        if (r == 1) {
            D_001A3149 = 0;
            func_025DD0();
            D_001A2C34->w_1C64 = 0;
            func_110298();
            D_0019C024 = 0;
            func_018918(1, 1);
        }
    }
}
