/* USA LEVEL_10.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0CE610.c
   (LEVEL_01.REL 0x0CE610, matched in PR #476), placed at 0x0CFA50. Calls and data
   use this module's local addresses. */
struct Widget {
    char unknown[0x20];
    unsigned int flags;
    char unknown24[0x15];
    unsigned char enabled;
};

extern struct Widget D_00335C80;
extern const unsigned char *D_001FCFAC;
extern unsigned char D_00335BD0;
extern unsigned int D_001FCFBC;
extern char *D_0020BDFC;
extern char D_0021D290[];

extern int func_0AF820(int id, int *bounds, float offset);
extern int func_0A9798(int *bounds);
extern int func_0A97C8(char *bounds);
extern int func_0A97F8(int *bounds);
extern int func_0A98B0(int *bounds);
extern void func_0AC4F8(struct Widget *, short x, short y, short width, short height, int color);
extern char *func_0A74F8(int);
extern void func_0CFBD0(void);
extern void func_131C58(int, char *, char *);

void func_0CE610(void)
{
    struct Widget *widget;
    int bounds[4];
    short x, y, width, height;
    unsigned int count;
    unsigned int i;
    const unsigned char *flags;
    char *first_table;

    func_0AF820(0x269, bounds, 0.0f);
    widget = &D_00335C80;
    x = func_0A9798(bounds);
    y = func_0A97C8((char *)bounds);
    width = func_0A97F8(bounds);
    height = func_0A98B0(bounds);
    func_0AC4F8(widget, x, y, width, height, 0x40602020);
    widget->flags |= 0x840;
    widget->enabled = 0;

    flags = D_001FCFAC + 0x8c0;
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
    D_001FCFBC = count;
    D_00335BD0 = count;

    first_table = func_0A74F8(0);
    D_0020BDFC = func_0A74F8(1) + 0x8000;
    func_0CFBD0();
    func_131C58(0, D_0021D290, first_table);
}
