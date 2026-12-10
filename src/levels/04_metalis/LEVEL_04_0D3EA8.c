/* USA LEVEL_04.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0CE610.c
   (LEVEL_01.REL 0x0CE610, matched in PR #476), placed at 0x0D3EA8. Calls and data
   use this module's local addresses. */
struct Widget {
    char unknown[0x20];
    unsigned int flags;
    char unknown24[0x15];
    unsigned char enabled;
};

extern struct Widget D_00347080;
extern const unsigned char *D_0020D12C;
extern unsigned char D_00346FD0;
extern unsigned int D_0020D13C;
extern char *D_0021C2BC;
extern char D_0022DC90[];

extern int func_0B3958(int id, int *bounds, float offset);
extern int func_0AD890(int *bounds);
extern int func_0AD8C0(char *bounds);
extern int func_0AD8F0(int *bounds);
extern int func_0AD9A8(int *bounds);
extern void func_0B0630(struct Widget *, short x, short y, short width, short height, int color);
extern char *func_0AB5F0(int);
extern void func_0D4028(void);
extern void func_140258(int, char *, char *);

void func_0CE610(void)
{
    struct Widget *widget;
    int bounds[4];
    short x, y, width, height;
    unsigned int count;
    unsigned int i;
    const unsigned char *flags;
    char *first_table;

    func_0B3958(0x269, bounds, 0.0f);
    widget = &D_00347080;
    x = func_0AD890(bounds);
    y = func_0AD8C0((char *)bounds);
    width = func_0AD8F0(bounds);
    height = func_0AD9A8(bounds);
    func_0B0630(widget, x, y, width, height, 0x40602020);
    widget->flags |= 0x840;
    widget->enabled = 0;

    flags = D_0020D12C + 0x8c0;
    count = 0;
    i = 0x77;
    do {
        unsigned char bit = 1;
        unsigned int next = i + 1;
        do {
            if (flags[i] & bit)
                ++count;
            bit <<= 1;
        } while (bit);
        i = next;
    } while (i < 0x7d);
    D_0020D13C = count;
    D_00346FD0 = count;

    first_table = func_0AB5F0(0);
    D_0021C2BC = func_0AB5F0(1) + 0x8000;
    func_0D4028();
    func_140258(0, D_0022DC90, first_table);
}
