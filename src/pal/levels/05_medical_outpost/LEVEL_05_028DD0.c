/* RAC5 role
 * Symbol: func_028DD0
 * Name: HandleHardcorePrompts
 * Kind: descriptive
 * Subsystem: Game mode
 * Confidence: high
 * Behavior: Poll the no-save warning and the hardcore defeat notice. Accepting either
 *   resets progress and requests a restart. Declining the warning clears the mode flag.
 * Evidence: Text 0x1721 offers Yes and No (0x173B and 0x164A). Text 0x1723 explains the
 *   restart with button 0x15E8. Both accept paths call func_019E40.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x028EC8
 */
struct Game {
    char pad_00[0x1940];
    unsigned int flags_1940;
    char pad_1944[0x1C64 - 0x1944];
    int w_1C64;
};

extern unsigned char D_001E3818;
extern unsigned char D_001E3819;
extern struct Game *D_001E332C;
extern unsigned char D_001DE79C;

extern int func_029068(int a);
extern void func_029128(void);
extern int func_12DE28(int id);
extern void func_0D54F8(int mode, const char *text, const char *first_option, const char *second_option);
extern int func_0D5000(void);
extern void func_027678(void);
extern int func_12E708(void);
extern int func_019E40(int a, int b);

void func_028DD0(void)
{
    int r;

    if (func_029068(7) != 0) {
        func_029128();
    }
    if (D_001E3818 != 0) {
        int a;
        int b;
        int c;

        a = func_12DE28(0x1721);
        b = func_12DE28(0x173B);
        c = func_12DE28(0x164A);
        func_0D54F8(3, (const char *)a, (const char *)b, (const char *)c);
        r = func_0D5000();
        if (r == 1) {
            D_001E3818 = 0;
            func_027678();
            D_001E332C->w_1C64 = 0;
            func_12E708();
            D_001DE79C = 0;
            func_019E40(1, 1);
        } else if (r == 2) {
            D_001E332C->flags_1940 &= ~0x800;
            D_001E3818 = 0;
        }
    } else if (D_001E3819 != 0) {
        int a;
        int b;

        a = func_12DE28(0x1723);
        b = func_12DE28(0x15E8);
        func_0D54F8(1, (const char *)a, (const char *)b, 0);
        r = func_0D5000();
        if (r == 1) {
            D_001E3819 = 0;
            func_027678();
            D_001E332C->w_1C64 = 0;
            func_12E708();
            D_001DE79C = 0;
            func_019E40(1, 1);
        }
    }
}
