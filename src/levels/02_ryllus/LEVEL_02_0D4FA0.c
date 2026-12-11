/* USA LEVEL_02.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0CE610.c
   (LEVEL_01.REL 0x0CE610, matched in PR #476), placed at 0x0D4FA0. Calls and data
   use this module's local addresses. */
struct Widget {
    char unknown[0x20];
    unsigned int flags;
    char unknown24[0x15];
    unsigned char enabled;
};

extern struct Widget D_00343D80;
extern const unsigned char *D_00208C2C;
extern unsigned char D_00343CD0;
extern unsigned int D_00208C3C;
extern char *D_00217DBC;
extern char D_00229290[];

extern int func_0B5018(int id, int *bounds, float offset);
extern int func_0AEF90(int *bounds);
extern int func_0AEFC0(char *bounds);
extern int func_0AEFF0(int *bounds);
extern int func_0AF0A8(int *bounds);
extern void func_0B1CF0(struct Widget *, short x, short y, short width, short height, int color);
extern char *func_0ACCF0(int);
extern void func_0D5120(void);
extern void func_13A188(int, char *, char *);

void func_0CE610(void)
{
    struct Widget *widget;
    int bounds[4];
    short x, y, width, height;
    unsigned int count;
    unsigned int i;
    const unsigned char *flags;
    char *first_table;

    func_0B5018(0x269, bounds, 0.0f);
    widget = &D_00343D80;
    x = func_0AEF90(bounds);
    y = func_0AEFC0((char *)bounds);
    width = func_0AEFF0(bounds);
    height = func_0AF0A8(bounds);
    func_0B1CF0(widget, x, y, width, height, 0x40602020);
    widget->flags |= 0x840;
    widget->enabled = 0;

    flags = D_00208C2C + 0x8c0;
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
    D_00208C3C = count;
    D_00343CD0 = count;

    first_table = func_0ACCF0(0);
    D_00217DBC = func_0ACCF0(1) + 0x8000;
    func_0D5120();
    func_13A188(0, D_00229290, first_table);
}
