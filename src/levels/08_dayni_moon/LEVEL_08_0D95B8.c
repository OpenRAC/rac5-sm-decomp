/* USA LEVEL_08.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0CE610.c
   (LEVEL_01.REL 0x0CE610, matched in PR #476), placed at 0x0D95B8. Calls and data
   use this module's local addresses. */
struct Widget {
    char unknown[0x20];
    unsigned int flags;
    char unknown24[0x15];
    unsigned char enabled;
};

extern struct Widget D_0037BB00;
extern const unsigned char *D_0023CB2C;
extern unsigned char D_0037BA50;
extern unsigned int D_0023CB3C;
extern char *D_0024BCBC;
extern char D_0025DF90[];

extern int func_0B9040(int id, int *bounds, float offset);
extern int func_0B2F78(int *bounds);
extern int func_0B2FA8(char *bounds);
extern int func_0B2FD8(int *bounds);
extern int func_0B3090(int *bounds);
extern void func_0B5D18(struct Widget *, short x, short y, short width, short height, int color);
extern char *func_0B0CD8(int);
extern void func_0D9738(void);
extern void func_145310(int, char *, char *);

void func_0CE610(void)
{
    struct Widget *widget;
    int bounds[4];
    short x, y, width, height;
    unsigned int count;
    unsigned int i;
    const unsigned char *flags;
    char *first_table;

    func_0B9040(0x269, bounds, 0.0f);
    widget = &D_0037BB00;
    x = func_0B2F78(bounds);
    y = func_0B2FA8((char *)bounds);
    width = func_0B2FD8(bounds);
    height = func_0B3090(bounds);
    func_0B5D18(widget, x, y, width, height, 0x40602020);
    widget->flags |= 0x840;
    widget->enabled = 0;

    flags = D_0023CB2C + 0x8c0;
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
    D_0023CB3C = count;
    D_0037BA50 = count;

    first_table = func_0B0CD8(0);
    D_0024BCBC = func_0B0CD8(1) + 0x8000;
    func_0D9738();
    func_145310(0, D_0025DF90, first_table);
}
