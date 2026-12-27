/* RAC5 role
 * Symbol: func_02A920
 * Name: HandleHardcorePrompts
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Poll the no-save warning and the hardcore defeat notice. Accepting either
 *   resets progress and requests a restart. Declining the warning clears the mode flag.
 * Evidence: Text 0x1721 offers Yes and No (0x173B and 0x164A). Text 0x1723 explains the
 *   restart with button 0x15E8. Both accept paths call func_01B208.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x02AA18
 */
struct Game {
    char pad_00[0x1940];
    unsigned int flags_1940;
    char pad_1944[0x1C64 - 0x1944];
    int w_1C64;
};

extern unsigned char D_00209118;
extern unsigned char D_00209119;
extern struct Game *D_00208C2C;
extern unsigned char D_0020409C;

extern int func_02ABB8(int a);
extern void func_02AC78(void);
extern int func_138860(int id);
extern void func_0DD8E0(int mode, const char *text, const char *first_option, const char *second_option);
extern int func_0DD3E8(void);
extern void func_0291C8(void);
extern int func_139140(void);
extern int func_01B208(int a, int b);

void func_02A920(void)
{
    int r;

    if (func_02ABB8(7) != 0) {
        func_02AC78();
    }
    if (D_00209118 != 0) {
        int a;
        int b;
        int c;

        a = func_138860(0x1721);
        b = func_138860(0x173B);
        c = func_138860(0x164A);
        func_0DD8E0(3, (const char *)a, (const char *)b, (const char *)c);
        r = func_0DD3E8();
        if (r == 1) {
            D_00209118 = 0;
            func_0291C8();
            D_00208C2C->w_1C64 = 0;
            func_139140();
            D_0020409C = 0;
            func_01B208(1, 1);
        } else if (r == 2) {
            D_00208C2C->flags_1940 &= ~0x800;
            D_00209118 = 0;
        }
    } else if (D_00209119 != 0) {
        int a;
        int b;

        a = func_138860(0x1723);
        b = func_138860(0x15E8);
        func_0DD8E0(1, (const char *)a, (const char *)b, 0);
        r = func_0DD3E8();
        if (r == 1) {
            D_00209119 = 0;
            func_0291C8();
            D_00208C2C->w_1C64 = 0;
            func_139140();
            D_0020409C = 0;
            func_01B208(1, 1);
        }
    }
}
