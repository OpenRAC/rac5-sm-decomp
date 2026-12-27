/* RAC5 role
 * Symbol: func_02A6D0
 * Name: HandleHardcorePrompts
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Poll the no-save warning and the hardcore defeat notice. Accepting either
 *   resets progress and requests a restart. Declining the warning clears the mode flag.
 * Evidence: Text 0x1721 offers Yes and No (0x173B and 0x164A). Text 0x1723 explains the
 *   restart with button 0x15E8. Both accept paths call func_01B220.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x02A7C8
 */
struct Game {
    char pad_00[0x1940];
    unsigned int flags_1940;
    char pad_1944[0x1C64 - 0x1944];
    int w_1C64;
};

extern unsigned char D_0023D018;
extern unsigned char D_0023D019;
extern struct Game *D_0023CB2C;
extern unsigned char D_00237F9C;

extern int func_02A968(int a);
extern void func_02AA28(void);
extern int func_1439E8(int id);
extern void func_0E1F10(int mode, const char *text, const char *first_option, const char *second_option);
extern int func_0E1A18(void);
extern void func_028F78(void);
extern int func_1442C8(void);
extern int func_01B220(int a, int b);

void func_02A6D0(void)
{
    int r;

    if (func_02A968(7) != 0) {
        func_02AA28();
    }
    if (D_0023D018 != 0) {
        int a;
        int b;
        int c;

        a = func_1439E8(0x1721);
        b = func_1439E8(0x173B);
        c = func_1439E8(0x164A);
        func_0E1F10(3, (const char *)a, (const char *)b, (const char *)c);
        r = func_0E1A18();
        if (r == 1) {
            D_0023D018 = 0;
            func_028F78();
            D_0023CB2C->w_1C64 = 0;
            func_1442C8();
            D_00237F9C = 0;
            func_01B220(1, 1);
        } else if (r == 2) {
            D_0023CB2C->flags_1940 &= ~0x800;
            D_0023D018 = 0;
        }
    } else if (D_0023D019 != 0) {
        int a;
        int b;

        a = func_1439E8(0x1723);
        b = func_1439E8(0x15E8);
        func_0E1F10(1, (const char *)a, (const char *)b, 0);
        r = func_0E1A18();
        if (r == 1) {
            D_0023D019 = 0;
            func_028F78();
            D_0023CB2C->w_1C64 = 0;
            func_1442C8();
            D_00237F9C = 0;
            func_01B220(1, 1);
        }
    }
}
