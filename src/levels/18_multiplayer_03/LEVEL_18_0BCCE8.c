/* USA LEVEL_18.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0CE610.c
   (LEVEL_01.REL 0x0CE610, matched in PR #476), placed at 0x0BCCE8. Calls and data
   use this module's local addresses. */
struct Widget {
    char unknown[0x20];
    unsigned int flags;
    char unknown24[0x15];
    unsigned char enabled;
};

extern struct Widget D_0027AC80;
extern const unsigned char *D_001A2F34;
extern unsigned char D_0027ABD0;
extern unsigned int D_001A2F68;
extern char *D_001B212C;
extern char D_001CA750[];

extern int func_09BE08(int id, int *bounds, float offset);
extern int func_095D20(int *bounds);
extern int func_095D50(char *bounds);
extern int func_095D80(int *bounds);
extern int func_095E38(int *bounds);
extern void func_098AE0(struct Widget *, short x, short y, short width, short height, int color);
extern char *func_0946D0(int);
extern void func_0BCE68(void);
extern void func_10F7F8(int, char *, char *);

void func_0CE610(void)
{
    struct Widget *widget;
    int bounds[4];
    short x, y, width, height;
    unsigned int count;
    unsigned int i;
    const unsigned char *flags;
    char *first_table;

    func_09BE08(0x269, bounds, 0.0f);
    widget = &D_0027AC80;
    x = func_095D20(bounds);
    y = func_095D50((char *)bounds);
    width = func_095D80(bounds);
    height = func_095E38(bounds);
    func_098AE0(widget, x, y, width, height, 0x40602020);
    widget->flags |= 0x840;
    widget->enabled = 0;

    flags = D_001A2F34 + 0x8c0;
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
    D_001A2F68 = count;
    D_0027ABD0 = count;

    first_table = func_0946D0(0);
    D_001B212C = func_0946D0(1) + 0x8000;
    func_0BCE68();
    func_10F7F8(0, D_001CA750, first_table);
}
