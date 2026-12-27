/* RAC5 role
 * Symbol: func_02A158
 * Name: HandleHardcorePrompts
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Poll the no-save warning and the hardcore defeat notice. Accepting either
 *   resets progress and requests a restart. Declining the warning clears the mode flag.
 * Evidence: Text 0x1721 offers Yes and No (0x173B and 0x164A). Text 0x1723 explains the
 *   restart with button 0x15E8. Both accept paths call func_01A8A8.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x02A250
 */
struct Game {
    char pad_00[0x1940];
    unsigned int flags_1940;
    char pad_1944[0x1C64 - 0x1944];
    int w_1C64;
};

extern unsigned char D_001F4498;
extern unsigned char D_001F4499;
extern struct Game *D_001F3FAC;
extern unsigned char D_001EF41C;

extern int func_02A3F0(int a);
extern void func_02A4B0(void);
extern int func_1324B0(int id);
extern void func_0D6F50(int mode, const char *text, const char *first_option, const char *second_option);
extern int func_0D6A58(void);
extern void func_028A00(void);
extern int func_132D90(void);
extern int func_01A8A8(int a, int b);

void func_02A158(void)
{
    int r;

    if (func_02A3F0(7) != 0) {
        func_02A4B0();
    }
    if (D_001F4498 != 0) {
        int a;
        int b;
        int c;

        a = func_1324B0(0x1721);
        b = func_1324B0(0x173B);
        c = func_1324B0(0x164A);
        func_0D6F50(3, (const char *)a, (const char *)b, (const char *)c);
        r = func_0D6A58();
        if (r == 1) {
            D_001F4498 = 0;
            func_028A00();
            D_001F3FAC->w_1C64 = 0;
            func_132D90();
            D_001EF41C = 0;
            func_01A8A8(1, 1);
        } else if (r == 2) {
            D_001F3FAC->flags_1940 &= ~0x800;
            D_001F4498 = 0;
        }
    } else if (D_001F4499 != 0) {
        int a;
        int b;

        a = func_1324B0(0x1723);
        b = func_1324B0(0x15E8);
        func_0D6F50(1, (const char *)a, (const char *)b, 0);
        r = func_0D6A58();
        if (r == 1) {
            D_001F4499 = 0;
            func_028A00();
            D_001F3FAC->w_1C64 = 0;
            func_132D90();
            D_001EF41C = 0;
            func_01A8A8(1, 1);
        }
    }
}
