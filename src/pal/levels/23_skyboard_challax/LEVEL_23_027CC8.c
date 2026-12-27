/* RAC5 role
 * Symbol: func_027CC8
 * Name: HandleHardcorePrompts
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Poll the no-save warning and the hardcore defeat notice. Accepting either
 *   resets progress and requests a restart. Declining the warning clears the mode flag.
 * Evidence: Text 0x1721 offers Yes and No (0x173B and 0x164A). Text 0x1723 explains the
 *   restart with button 0x15E8. Both accept paths call func_0193B8.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x027D60
 */
struct Game {
    char pad_00[0x1940];
    unsigned int flags_1940;
    char pad_1944[0x1C64 - 0x1944];
    int w_1C64;
};

extern unsigned char D_001C7898;
extern unsigned char D_001C7899;
extern struct Game *D_001C73AC;
extern unsigned char D_001C281C;

extern int func_027F60(int a);
extern void func_028020(void);
extern int func_123C28(int id);
extern void func_0CDD80(int mode, const char *text, const char *first_option, const char *second_option);
extern int func_0CD888(void);
extern void func_026570(void);
extern int func_124508(void);
extern int func_0193B8(int a, int b);

void func_027CC8(void)
{
    int r;

    if (func_027F60(7) != 0) {
        func_028020();
    }
    if (D_001C7898 != 0) {
        int a;
        int b;
        int c;

        a = func_123C28(0x1721);
        b = func_123C28(0x173B);
        c = func_123C28(0x164A);
        func_0CDD80(3, (const char *)a, (const char *)b, (const char *)c);
        r = func_0CD888();
        if (r == 1) {
            D_001C7898 = 0;
            func_026570();
            D_001C73AC->w_1C64 = 0;
            func_124508();
            D_001C281C = 0;
            func_0193B8(1, 1);
        } else if (r == 2) {
            D_001C73AC->flags_1940 &= ~0x800;
            D_001C7898 = 0;
        }
    } else if (D_001C7899 != 0) {
        int a;
        int b;

        a = func_123C28(0x1723);
        b = func_123C28(0x15E8);
        func_0CDD80(1, (const char *)a, (const char *)b, 0);
        r = func_0CD888();
        if (r == 1) {
            D_001C7899 = 0;
            func_026570();
            D_001C73AC->w_1C64 = 0;
            func_124508();
            D_001C281C = 0;
            func_0193B8(1, 1);
        }
    }
}
