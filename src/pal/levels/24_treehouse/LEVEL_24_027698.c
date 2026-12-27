/* RAC5 role
 * Symbol: func_027698
 * Name: HandleHardcorePrompts
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Poll the no-save warning and the hardcore defeat notice. Accepting either
 *   resets progress and requests a restart. Declining the warning clears the mode flag.
 * Evidence: Text 0x1721 offers Yes and No (0x173B and 0x164A). Text 0x1723 explains the
 *   restart with button 0x15E8. Both accept paths call func_018E98.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x027730
 */
struct Game {
    char pad_00[0x1940];
    unsigned int flags_1940;
    char pad_1944[0x1C64 - 0x1944];
    int w_1C64;
};

extern unsigned char D_001C5118;
extern unsigned char D_001C5119;
extern struct Game *D_001C4C2C;
extern unsigned char D_001C009C;

extern int func_027930(int a);
extern void func_0279F0(void);
extern int func_127FB0(int id);
extern void func_0D08A8(int mode, const char *text, const char *first_option, const char *second_option);
extern int func_0D03B0(void);
extern void func_025F40(void);
extern int func_128890(void);
extern int func_018E98(int a, int b);

void func_027698(void)
{
    int r;

    if (func_027930(7) != 0) {
        func_0279F0();
    }
    if (D_001C5118 != 0) {
        int a;
        int b;
        int c;

        a = func_127FB0(0x1721);
        b = func_127FB0(0x173B);
        c = func_127FB0(0x164A);
        func_0D08A8(3, (const char *)a, (const char *)b, (const char *)c);
        r = func_0D03B0();
        if (r == 1) {
            D_001C5118 = 0;
            func_025F40();
            D_001C4C2C->w_1C64 = 0;
            func_128890();
            D_001C009C = 0;
            func_018E98(1, 1);
        } else if (r == 2) {
            D_001C4C2C->flags_1940 &= ~0x800;
            D_001C5118 = 0;
        }
    } else if (D_001C5119 != 0) {
        int a;
        int b;

        a = func_127FB0(0x1723);
        b = func_127FB0(0x15E8);
        func_0D08A8(1, (const char *)a, (const char *)b, 0);
        r = func_0D03B0();
        if (r == 1) {
            D_001C5119 = 0;
            func_025F40();
            D_001C4C2C->w_1C64 = 0;
            func_128890();
            D_001C009C = 0;
            func_018E98(1, 1);
        }
    }
}
