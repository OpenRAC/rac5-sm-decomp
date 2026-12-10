/* USA LEVEL_03.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0CE610.c
   (LEVEL_01.REL 0x0CE610, matched in PR #476), placed at 0x0CE3F8. Calls and data
   use this module's local addresses. */
struct Widget {
    char unknown[0x20];
    unsigned int flags;
    char unknown24[0x15];
    unsigned char enabled;
};

extern struct Widget D_00347700;
extern const unsigned char *D_0020C62C;
extern unsigned char D_00347650;
extern unsigned int D_0020C63C;
extern char *D_0021B47C;
extern char D_0022D210[];

extern int func_0AE488(int id, int *bounds, float offset);
extern int func_0A8400(int *bounds);
extern int func_0A8430(char *bounds);
extern int func_0A8460(int *bounds);
extern int func_0A8518(int *bounds);
extern void func_0AB160(struct Widget *, short x, short y, short width, short height, int color);
extern char *func_0A6160(int);
extern void func_0CE578(void);
extern void func_1321A0(int, char *, char *);

void func_0CE610(void)
{
    struct Widget *widget;
    int bounds[4];
    short x, y, width, height;
    unsigned int count;
    unsigned int i;
    const unsigned char *flags;
    char *first_table;

    func_0AE488(0x269, bounds, 0.0f);
    widget = &D_00347700;
    x = func_0A8400(bounds);
    y = func_0A8430((char *)bounds);
    width = func_0A8460(bounds);
    height = func_0A8518(bounds);
    func_0AB160(widget, x, y, width, height, 0x40602020);
    widget->flags |= 0x840;
    widget->enabled = 0;

    flags = D_0020C62C + 0x8c0;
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
    D_0020C63C = count;
    D_00347650 = count;

    first_table = func_0A6160(0);
    D_0021B47C = func_0A6160(1) + 0x8000;
    func_0CE578();
    func_1321A0(0, D_0022D210, first_table);
}
