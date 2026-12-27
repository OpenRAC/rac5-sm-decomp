/* RAC5 role
 * Symbol: func_028540
 * Name: HandleHardcorePrompts
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Poll the no-save warning and the hardcore defeat notice. Accepting either
 *   resets progress and requests a restart. Declining the warning clears the mode flag.
 * Evidence: Text 0x1721 offers Yes and No (0x173B and 0x164A). Text 0x1723 explains the
 *   restart with button 0x15E8. Both accept paths call func_0190A8.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x028638
 */
struct Game {
    char pad_00[0x1940];
    unsigned int flags_1940;
    char pad_1944[0x1C64 - 0x1944];
    int w_1C64;
};

extern unsigned char D_001E3398;
extern unsigned char D_001E3399;
extern struct Game *D_001E2EAC;
extern unsigned char D_001DE31C;

extern int func_0287D8(int a);
extern void func_028898(void);
extern int func_128B80(int id);
extern void func_0D1850(int mode, const char *text, const char *first_option, const char *second_option);
extern int func_0D1358(void);
extern void func_026DE8(void);
extern int func_129460(void);
extern int func_0190A8(int a, int b);

void func_028540(void)
{
    int r;

    if (func_0287D8(7) != 0) {
        func_028898();
    }
    if (D_001E3398 != 0) {
        int a;
        int b;
        int c;

        a = func_128B80(0x1721);
        b = func_128B80(0x173B);
        c = func_128B80(0x164A);
        func_0D1850(3, (const char *)a, (const char *)b, (const char *)c);
        r = func_0D1358();
        if (r == 1) {
            D_001E3398 = 0;
            func_026DE8();
            D_001E2EAC->w_1C64 = 0;
            func_129460();
            D_001DE31C = 0;
            func_0190A8(1, 1);
        } else if (r == 2) {
            D_001E2EAC->flags_1940 &= ~0x800;
            D_001E3398 = 0;
        }
    } else if (D_001E3399 != 0) {
        int a;
        int b;

        a = func_128B80(0x1723);
        b = func_128B80(0x15E8);
        func_0D1850(1, (const char *)a, (const char *)b, 0);
        r = func_0D1358();
        if (r == 1) {
            D_001E3399 = 0;
            func_026DE8();
            D_001E2EAC->w_1C64 = 0;
            func_129460();
            D_001DE31C = 0;
            func_0190A8(1, 1);
        }
    }
}
