/* USA LEVEL_20.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0CE610.c
   (LEVEL_01.REL 0x0CE610, matched in PR #476), placed at 0x0A8240. Calls and data
   use this module's local addresses. */
struct Widget {
    char unknown[0x20];
    unsigned int flags;
    char unknown24[0x15];
    unsigned char enabled;
};

extern struct Widget D_0019E140;
extern const unsigned char *D_00104194;
extern unsigned char D_0019E090;
extern unsigned int D_001041C8;
extern char *D_0011338C;
extern char D_0012A250[];

extern int func_0874F0(int id, int *bounds, float offset);
extern int func_081408(int *bounds);
extern int func_081438(char *bounds);
extern int func_081468(int *bounds);
extern int func_081520(int *bounds);
extern void func_0841C8(struct Widget *, short x, short y, short width, short height, int color);
extern char *func_07FDB8(int);
extern void func_0A83C0(void);
extern void func_0E3930(int, char *, char *);

void func_0CE610(void)
{
    struct Widget *widget;
    int bounds[4];
    short x, y, width, height;
    unsigned int count;
    unsigned int i;
    const unsigned char *flags;
    char *first_table;

    func_0874F0(0x269, bounds, 0.0f);
    widget = &D_0019E140;
    x = func_081408(bounds);
    y = func_081438((char *)bounds);
    width = func_081468(bounds);
    height = func_081520(bounds);
    func_0841C8(widget, x, y, width, height, 0x40602020);
    widget->flags |= 0x840;
    widget->enabled = 0;

    flags = D_00104194 + 0x8c0;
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
    D_001041C8 = count;
    D_0019E090 = count;

    first_table = func_07FDB8(0);
    D_0011338C = func_07FDB8(1) + 0x8000;
    func_0A83C0();
    func_0E3930(0, D_0012A250, first_table);
}
