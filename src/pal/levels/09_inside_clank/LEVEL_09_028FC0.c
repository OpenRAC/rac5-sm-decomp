/* RAC5 role
 * Symbol: func_028FC0
 * Name: HandleHardcorePrompts
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Poll the no-save warning and the hardcore defeat notice. Accepting either
 *   resets progress and requests a restart. Declining the warning clears the mode flag.
 * Evidence: Text 0x1721 offers Yes and No (0x173B and 0x164A). Text 0x1723 explains the
 *   restart with button 0x15E8. Both accept paths call func_019C98.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0290B8
 */
struct Game {
    char pad_00[0x1940];
    unsigned int flags_1940;
    char pad_1944[0x1C64 - 0x1944];
    int w_1C64;
};

extern unsigned char D_001DE298;
extern unsigned char D_001DE299;
extern struct Game *D_001DDDAC;
extern unsigned char D_001D921C;

extern int func_029258(int a);
extern void func_029318(void);
extern int func_12B448(int id);
extern void func_0D4200(int mode, const char *text, const char *first_option, const char *second_option);
extern int func_0D3D08(void);
extern void func_027868(void);
extern int func_12BD28(void);
extern int func_019C98(int a, int b);

void func_028FC0(void)
{
    int r;

    if (func_029258(7) != 0) {
        func_029318();
    }
    if (D_001DE298 != 0) {
        int a;
        int b;
        int c;

        a = func_12B448(0x1721);
        b = func_12B448(0x173B);
        c = func_12B448(0x164A);
        func_0D4200(3, (const char *)a, (const char *)b, (const char *)c);
        r = func_0D3D08();
        if (r == 1) {
            D_001DE298 = 0;
            func_027868();
            D_001DDDAC->w_1C64 = 0;
            func_12BD28();
            D_001D921C = 0;
            func_019C98(1, 1);
        } else if (r == 2) {
            D_001DDDAC->flags_1940 &= ~0x800;
            D_001DE298 = 0;
        }
    } else if (D_001DE299 != 0) {
        int a;
        int b;

        a = func_12B448(0x1723);
        b = func_12B448(0x15E8);
        func_0D4200(1, (const char *)a, (const char *)b, 0);
        r = func_0D3D08();
        if (r == 1) {
            D_001DE299 = 0;
            func_027868();
            D_001DDDAC->w_1C64 = 0;
            func_12BD28();
            D_001D921C = 0;
            func_019C98(1, 1);
        }
    }
}
