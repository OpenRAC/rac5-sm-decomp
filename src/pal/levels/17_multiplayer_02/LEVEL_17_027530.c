/* RAC5 role
 * Symbol: func_027530
 * Name: HandleHardcorePrompts
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Poll the no-save warning and the hardcore defeat notice. Accepting either
 *   resets progress and requests a restart. Declining the warning clears the mode flag.
 * Evidence: Text 0x1721 offers Yes and No (0x173B and 0x164A). Text 0x1723 explains the
 *   restart with button 0x15E8. Both accept paths call func_018598.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0275F8
 */
struct Game {
    char pad_00[0x1940];
    unsigned int flags_1940;
    char pad_1944[0x1C64 - 0x1944];
    int w_1C64;
};

extern unsigned char D_001955C8;
extern unsigned char D_001955C9;
extern struct Game *D_001950B4;
extern unsigned char D_0018E4A4;

extern int func_0277B8(int a);
extern void func_027878(void);
extern int func_10E8A8(int id);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
extern int func_0C5690(void);
extern void func_025BA8(void);
extern int func_10F170(void);
extern int func_018598(int a, int b);

void func_027530(void)
{
    int r;

    if (func_0277B8(7) != 0) {
        func_027878();
    }
    if (D_001955C8 != 0) {
        int a;
        int b;
        int c;

        a = func_10E8A8(0x1721);
        b = func_10E8A8(0x173B);
        c = func_10E8A8(0x164A);
        func_0C5B88(3, (const char *)a, (const char *)b, (const char *)c);
        r = func_0C5690();
        if (r == 1) {
            D_001955C8 = 0;
            func_025BA8();
            D_001950B4->w_1C64 = 0;
            func_10F170();
            D_0018E4A4 = 0;
            func_018598(1, 1);
        } else if (r == 2) {
            D_001950B4->flags_1940 &= ~0x800;
            D_001955C8 = 0;
        }
    } else if (D_001955C9 != 0) {
        int a;
        int b;

        a = func_10E8A8(0x1723);
        b = func_10E8A8(0x15E8);
        func_0C5B88(1, (const char *)a, (const char *)b, 0);
        r = func_0C5690();
        if (r == 1) {
            D_001955C9 = 0;
            func_025BA8();
            D_001950B4->w_1C64 = 0;
            func_10F170();
            D_0018E4A4 = 0;
            func_018598(1, 1);
        }
    }
}
