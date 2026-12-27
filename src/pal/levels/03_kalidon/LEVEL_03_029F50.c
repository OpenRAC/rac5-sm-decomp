/* RAC5 role
 * Symbol: func_029F50
 * Name: HandleHardcorePrompts
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Poll the no-save warning and the hardcore defeat notice. Accepting either
 *   resets progress and requests a restart. Declining the warning clears the mode flag.
 * Evidence: Text 0x1721 offers Yes and No (0x173B and 0x164A). Text 0x1723 explains the
 *   restart with button 0x15E8. Both accept paths call func_01A610.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x02A048
 */
struct Game {
    char pad_00[0x1940];
    unsigned int flags_1940;
    char pad_1944[0x1C64 - 0x1944];
    int w_1C64;
};

extern unsigned char D_0020CB18;
extern unsigned char D_0020CB19;
extern struct Game *D_0020C62C;
extern unsigned char D_00207A9C;

extern int func_02A1E8(int a);
extern void func_02A2A8(void);
extern int func_130878(int id);
extern void func_0D6D38(int mode, const char *text, const char *first_option, const char *second_option);
extern int func_0D6840(void);
extern void func_0287F8(void);
extern int func_131158(void);
extern int func_01A610(int a, int b);

void func_029F50(void)
{
    int r;

    if (func_02A1E8(7) != 0) {
        func_02A2A8();
    }
    if (D_0020CB18 != 0) {
        int a;
        int b;
        int c;

        a = func_130878(0x1721);
        b = func_130878(0x173B);
        c = func_130878(0x164A);
        func_0D6D38(3, (const char *)a, (const char *)b, (const char *)c);
        r = func_0D6840();
        if (r == 1) {
            D_0020CB18 = 0;
            func_0287F8();
            D_0020C62C->w_1C64 = 0;
            func_131158();
            D_00207A9C = 0;
            func_01A610(1, 1);
        } else if (r == 2) {
            D_0020C62C->flags_1940 &= ~0x800;
            D_0020CB18 = 0;
        }
    } else if (D_0020CB19 != 0) {
        int a;
        int b;

        a = func_130878(0x1723);
        b = func_130878(0x15E8);
        func_0D6D38(1, (const char *)a, (const char *)b, 0);
        r = func_0D6840();
        if (r == 1) {
            D_0020CB19 = 0;
            func_0287F8();
            D_0020C62C->w_1C64 = 0;
            func_131158();
            D_00207A9C = 0;
            func_01A610(1, 1);
        }
    }
}
