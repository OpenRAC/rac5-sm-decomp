/* RAC5 role
 * Symbol: func_029C00
 * Name: HandleHardcorePrompts
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Poll the no-save warning and the hardcore defeat notice. Accepting either
 *   resets progress and requests a restart. Declining the warning clears the mode flag.
 * Evidence: Text 0x1721 offers Yes and No (0x173B and 0x164A). Text 0x1723 explains the
 *   restart with button 0x15E8. Both accept paths call func_01A528.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x029CF8
 */
struct Game {
    char pad_00[0x1940];
    unsigned int flags_1940;
    char pad_1944[0x1C64 - 0x1944];
    int w_1C64;
};

extern unsigned char D_0020D618;
extern unsigned char D_0020D619;
extern struct Game *D_0020D12C;
extern unsigned char D_0020859C;

extern int func_029E98(int a);
extern void func_029F58(void);
extern int func_13E930(int id);
extern void func_0DC800(int mode, const char *text, const char *first_option, const char *second_option);
extern int func_0DC308(void);
extern void func_0284A8(void);
extern int func_13F210(void);
extern int func_01A528(int a, int b);

void func_029C00(void)
{
    int r;

    if (func_029E98(7) != 0) {
        func_029F58();
    }
    if (D_0020D618 != 0) {
        int a;
        int b;
        int c;

        a = func_13E930(0x1721);
        b = func_13E930(0x173B);
        c = func_13E930(0x164A);
        func_0DC800(3, (const char *)a, (const char *)b, (const char *)c);
        r = func_0DC308();
        if (r == 1) {
            D_0020D618 = 0;
            func_0284A8();
            D_0020D12C->w_1C64 = 0;
            func_13F210();
            D_0020859C = 0;
            func_01A528(1, 1);
        } else if (r == 2) {
            D_0020D12C->flags_1940 &= ~0x800;
            D_0020D618 = 0;
        }
    } else if (D_0020D619 != 0) {
        int a;
        int b;

        a = func_13E930(0x1723);
        b = func_13E930(0x15E8);
        func_0DC800(1, (const char *)a, (const char *)b, 0);
        r = func_0DC308();
        if (r == 1) {
            D_0020D619 = 0;
            func_0284A8();
            D_0020D12C->w_1C64 = 0;
            func_13F210();
            D_0020859C = 0;
            func_01A528(1, 1);
        }
    }
}
