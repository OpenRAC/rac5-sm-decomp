/* USA LEVEL_09.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0CE610.c
   (LEVEL_01.REL 0x0CE610, matched in PR #476), placed at 0x0CB8C0. Calls and data
   use this module's local addresses. */
struct Widget {
    char unknown[0x20];
    unsigned int flags;
    char unknown24[0x15];
    unsigned char enabled;
};

extern struct Widget D_00314000;
extern const unsigned char *D_001DDDAC;
extern unsigned char D_00313F50;
extern unsigned int D_001DDDBC;
extern char *D_001ECBFC;
extern char D_001FDF10[];

extern int func_0AB9B8(int id, int *bounds, float offset);
extern int func_0A5930(int *bounds);
extern int func_0A5960(char *bounds);
extern int func_0A5990(int *bounds);
extern int func_0A5A48(int *bounds);
extern void func_0A8690(struct Widget *, short x, short y, short width, short height, int color);
extern char *func_0A3690(int);
extern void func_0CBA40(void);
extern void func_12CD70(int, char *, char *);

void func_0CE610(void)
{
    struct Widget *widget;
    int bounds[4];
    short x, y, width, height;
    unsigned int count;
    unsigned int i;
    const unsigned char *flags;
    char *first_table;

    func_0AB9B8(0x269, bounds, 0.0f);
    widget = &D_00314000;
    x = func_0A5930(bounds);
    y = func_0A5960((char *)bounds);
    width = func_0A5990(bounds);
    height = func_0A5A48(bounds);
    func_0A8690(widget, x, y, width, height, 0x40602020);
    widget->flags |= 0x840;
    widget->enabled = 0;

    flags = D_001DDDAC + 0x8c0;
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
    D_001DDDBC = count;
    D_00313F50 = count;

    first_table = func_0A3690(0);
    D_001ECBFC = func_0A3690(1) + 0x8000;
    func_0CBA40();
    func_12CD70(0, D_001FDF10, first_table);
}
