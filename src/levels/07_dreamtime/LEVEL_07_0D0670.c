/* USA LEVEL_07.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0CE610.c
   (LEVEL_01.REL 0x0CE610, matched in PR #476), placed at 0x0D0670. Calls and data
   use this module's local addresses. */
struct Widget {
    char unknown[0x20];
    unsigned int flags;
    char unknown24[0x15];
    unsigned char enabled;
};

extern struct Widget D_00342180;
extern const unsigned char *D_002082AC;
extern unsigned char D_003420D0;
extern unsigned int D_002082BC;
extern char *D_002170FC;
extern char D_00229010[];

extern int func_0B0708(int id, int *bounds, float offset);
extern int func_0AA680(int *bounds);
extern int func_0AA6B0(char *bounds);
extern int func_0AA6E0(int *bounds);
extern int func_0AA798(int *bounds);
extern void func_0AD3E0(struct Widget *, short x, short y, short width, short height, int color);
extern char *func_0A83E0(int);
extern void func_0D07F0(void);
extern void func_136DD8(int, char *, char *);

void func_0CE610(void)
{
    struct Widget *widget;
    int bounds[4];
    short x, y, width, height;
    unsigned int count;
    unsigned int i;
    const unsigned char *flags;
    char *first_table;

    func_0B0708(0x269, bounds, 0.0f);
    widget = &D_00342180;
    x = func_0AA680(bounds);
    y = func_0AA6B0((char *)bounds);
    width = func_0AA6E0(bounds);
    height = func_0AA798(bounds);
    func_0AD3E0(widget, x, y, width, height, 0x40602020);
    widget->flags |= 0x840;
    widget->enabled = 0;

    flags = D_002082AC + 0x8c0;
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
    D_002082BC = count;
    D_003420D0 = count;

    first_table = func_0A83E0(0);
    D_002170FC = func_0A83E0(1) + 0x8000;
    func_0D07F0();
    func_136DD8(0, D_00229010, first_table);
}
