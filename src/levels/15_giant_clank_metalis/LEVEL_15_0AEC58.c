/* USA LEVEL_15.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0CE610.c
   (LEVEL_01.REL 0x0CE610, matched in PR #476), placed at 0x0AEC58. Calls and data
   use this module's local addresses. */
struct Widget {
    char unknown[0x20];
    unsigned int flags;
    char unknown24[0x15];
    unsigned char enabled;
};

extern struct Widget D_002440C0;
extern const unsigned char *D_00148C2C;
extern unsigned char D_00244010;
extern unsigned int D_00148C3C;
extern char *D_00157A7C;
extern char D_00168A90[];

extern int func_08EFD0(int id, int *bounds, float offset);
extern int func_088F48(int *bounds);
extern int func_088F78(char *bounds);
extern int func_088FA8(int *bounds);
extern int func_089060(int *bounds);
extern void func_08BCA8(struct Widget *, short x, short y, short width, short height, int color);
extern char *func_086CA8(int);
extern void func_0AEDD8(void);
extern void func_0F2CA0(int, char *, char *);

void func_0CE610(void)
{
    struct Widget *widget;
    int bounds[4];
    short x, y, width, height;
    unsigned int count;
    unsigned int i;
    const unsigned char *flags;
    char *first_table;

    func_08EFD0(0x269, bounds, 0.0f);
    widget = &D_002440C0;
    x = func_088F48(bounds);
    y = func_088F78((char *)bounds);
    width = func_088FA8(bounds);
    height = func_089060(bounds);
    func_08BCA8(widget, x, y, width, height, 0x40602020);
    widget->flags |= 0x840;
    widget->enabled = 0;

    flags = D_00148C2C + 0x8c0;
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
    D_00148C3C = count;
    D_00244010 = count;

    first_table = func_086CA8(0);
    D_00157A7C = func_086CA8(1) + 0x8000;
    func_0AEDD8();
    func_0F2CA0(0, D_00168A90, first_table);
}
