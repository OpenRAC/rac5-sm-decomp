/* RAC5 role
 * Symbol: func_023930
 * Name: HandleHardcorePrompts
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Poll the no-save warning and the hardcore defeat notice. Accepting either
 *   resets progress and requests a restart. Declining the warning clears the mode flag.
 * Evidence: Text 0x1721 offers Yes and No (0x173B and 0x164A). Text 0x1723 explains the
 *   restart with button 0x15E8. Both accept paths call func_016A90.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x023998
 */
struct Game {
    char pad_00[0x1940];
    unsigned int flags_1940;
    char pad_1944[0x1C64 - 0x1944];
    int w_1C64;
};

extern unsigned char D_00149118;
extern unsigned char D_00149119;
extern struct Game *D_00148C2C;
extern unsigned char D_00144084;

extern int func_023BC8(int a);
extern void func_023C88(void);
extern int func_0F1378(int id);
extern void func_0B7590(int mode, const char *text, const char *first_option, const char *second_option);
extern int func_0B7098(void);
extern void func_0225B8(void);
extern int func_0F1C58(void);
extern int func_016A90(int a, int b);

void func_023930(void)
{
    int r;

    if (func_023BC8(7) != 0) {
        func_023C88();
    }
    if (D_00149118 != 0) {
        int a;
        int b;
        int c;

        a = func_0F1378(0x1721);
        b = func_0F1378(0x173B);
        c = func_0F1378(0x164A);
        func_0B7590(3, (const char *)a, (const char *)b, (const char *)c);
        r = func_0B7098();
        if (r == 1) {
            D_00149118 = 0;
            func_0225B8();
            D_00148C2C->w_1C64 = 0;
            func_0F1C58();
            D_00144084 = 0;
            func_016A90(1, 1);
        } else if (r == 2) {
            D_00148C2C->flags_1940 &= ~0x800;
            D_00149118 = 0;
        }
    } else if (D_00149119 != 0) {
        int a;
        int b;

        a = func_0F1378(0x1723);
        b = func_0F1378(0x15E8);
        func_0B7590(1, (const char *)a, (const char *)b, 0);
        r = func_0B7098();
        if (r == 1) {
            D_00149119 = 0;
            func_0225B8();
            D_00148C2C->w_1C64 = 0;
            func_0F1C58();
            D_00144084 = 0;
            func_016A90(1, 1);
        }
    }
}
