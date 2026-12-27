/* RAC5 role
 * Symbol: func_0246F0
 * Name: HandleHardcorePrompts
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Poll the no-save warning and the hardcore defeat notice. Accepting either
 *   resets progress and requests a restart. Declining the warning clears the mode flag.
 * Evidence: Text 0x1721 offers Yes and No (0x173B and 0x164A). Text 0x1723 explains the
 *   restart with button 0x15E8. Both accept paths call func_016EC0.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x024788
 */
struct Game {
    char pad_00[0x1940];
    unsigned int flags_1940;
    char pad_1944[0x1C64 - 0x1944];
    int w_1C64;
};

extern unsigned char D_00153818;
extern unsigned char D_00153819;
extern struct Game *D_0015332C;
extern unsigned char D_0014E79C;

extern int func_024988(int a);
extern void func_024A48(void);
extern int func_109980(int id);
extern void func_0C5490(int mode, const char *text, const char *first_option, const char *second_option);
extern int func_0C4F98(void);
extern void func_022F98(void);
extern int func_10A260(void);
extern int func_016EC0(int a, int b);

void func_0246F0(void)
{
    int r;

    if (func_024988(7) != 0) {
        func_024A48();
    }
    if (D_00153818 != 0) {
        int a;
        int b;
        int c;

        a = func_109980(0x1721);
        b = func_109980(0x173B);
        c = func_109980(0x164A);
        func_0C5490(3, (const char *)a, (const char *)b, (const char *)c);
        r = func_0C4F98();
        if (r == 1) {
            D_00153818 = 0;
            func_022F98();
            D_0015332C->w_1C64 = 0;
            func_10A260();
            D_0014E79C = 0;
            func_016EC0(1, 1);
        } else if (r == 2) {
            D_0015332C->flags_1940 &= ~0x800;
            D_00153818 = 0;
        }
    } else if (D_00153819 != 0) {
        int a;
        int b;

        a = func_109980(0x1723);
        b = func_109980(0x15E8);
        func_0C5490(1, (const char *)a, (const char *)b, 0);
        r = func_0C4F98();
        if (r == 1) {
            D_00153819 = 0;
            func_022F98();
            D_0015332C->w_1C64 = 0;
            func_10A260();
            D_0014E79C = 0;
            func_016EC0(1, 1);
        }
    }
}
