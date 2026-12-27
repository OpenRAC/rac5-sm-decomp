/* RAC5 role
 * Symbol: func_02A498
 * Name: HandleHardcorePrompts
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Poll the no-save warning and the hardcore defeat notice. Accepting either
 *   resets progress and requests a restart. Declining the warning clears the mode flag.
 * Evidence: Text 0x1721 offers Yes and No (0x173B and 0x164A). Text 0x1723 explains the
 *   restart with button 0x15E8. Both accept paths call func_01AF68.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x02A590
 */
struct Game {
    char pad_00[0x1940];
    unsigned int flags_1940;
    char pad_1944[0x1C64 - 0x1944];
    int w_1C64;
};

extern unsigned char D_00208798;
extern unsigned char D_00208799;
extern struct Game *D_002082AC;
extern unsigned char D_0020371C;

extern int func_02A730(int a);
extern void func_02A7F0(void);
extern int func_1354B0(int id);
extern void func_0D8FB0(int mode, const char *text, const char *first_option, const char *second_option);
extern int func_0D8AB8(void);
extern void func_028D40(void);
extern int func_135D90(void);
extern int func_01AF68(int a, int b);

void func_02A498(void)
{
    int r;

    if (func_02A730(7) != 0) {
        func_02A7F0();
    }
    if (D_00208798 != 0) {
        int a;
        int b;
        int c;

        a = func_1354B0(0x1721);
        b = func_1354B0(0x173B);
        c = func_1354B0(0x164A);
        func_0D8FB0(3, (const char *)a, (const char *)b, (const char *)c);
        r = func_0D8AB8();
        if (r == 1) {
            D_00208798 = 0;
            func_028D40();
            D_002082AC->w_1C64 = 0;
            func_135D90();
            D_0020371C = 0;
            func_01AF68(1, 1);
        } else if (r == 2) {
            D_002082AC->flags_1940 &= ~0x800;
            D_00208798 = 0;
        }
    } else if (D_00208799 != 0) {
        int a;
        int b;

        a = func_1354B0(0x1723);
        b = func_1354B0(0x15E8);
        func_0D8FB0(1, (const char *)a, (const char *)b, 0);
        r = func_0D8AB8();
        if (r == 1) {
            D_00208799 = 0;
            func_028D40();
            D_002082AC->w_1C64 = 0;
            func_135D90();
            D_0020371C = 0;
            func_01AF68(1, 1);
        }
    }
}
