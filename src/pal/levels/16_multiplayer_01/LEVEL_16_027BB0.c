/* RAC5 role
 * Symbol: func_027BB0
 * Name: HandleHardcorePrompts
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Poll the no-save warning and the hardcore defeat notice. Accepting either
 *   resets progress and requests a restart. Declining the warning clears the mode flag.
 * Evidence: Text 0x1721 offers Yes and No (0x173B and 0x164A). Text 0x1723 explains the
 *   restart with button 0x15E8. Both accept paths call func_018C18.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x027C78
 */
struct Game {
    char pad_00[0x1940];
    unsigned int flags_1940;
    char pad_1944[0x1C64 - 0x1944];
    int w_1C64;
};

extern unsigned char D_001A1FC8;
extern unsigned char D_001A1FC9;
extern struct Game *D_001A1AB4;
extern unsigned char D_0019AEA4;

extern int func_027E38(int a);
extern void func_027EF8(void);
extern int func_10F330(int id);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern int func_0C6150(void);
extern void func_026228(void);
extern int func_10FBF8(void);
extern int func_018C18(int a, int b);

void func_027BB0(void)
{
    int r;

    if (func_027E38(7) != 0) {
        func_027EF8();
    }
    if (D_001A1FC8 != 0) {
        int a;
        int b;
        int c;

        a = func_10F330(0x1721);
        b = func_10F330(0x173B);
        c = func_10F330(0x164A);
        func_0C6648(3, (const char *)a, (const char *)b, (const char *)c);
        r = func_0C6150();
        if (r == 1) {
            D_001A1FC8 = 0;
            func_026228();
            D_001A1AB4->w_1C64 = 0;
            func_10FBF8();
            D_0019AEA4 = 0;
            func_018C18(1, 1);
        } else if (r == 2) {
            D_001A1AB4->flags_1940 &= ~0x800;
            D_001A1FC8 = 0;
        }
    } else if (D_001A1FC9 != 0) {
        int a;
        int b;

        a = func_10F330(0x1723);
        b = func_10F330(0x15E8);
        func_0C6648(1, (const char *)a, (const char *)b, 0);
        r = func_0C6150();
        if (r == 1) {
            D_001A1FC9 = 0;
            func_026228();
            D_001A1AB4->w_1C64 = 0;
            func_10FBF8();
            D_0019AEA4 = 0;
            func_018C18(1, 1);
        }
    }
}
