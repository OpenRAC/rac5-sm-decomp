/* USA LEVEL_17.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0CE610.c
   (LEVEL_01.REL 0x0CE610, matched in PR #476), placed at 0x0BD250. Calls and data
   use this module's local addresses. */
struct Widget {
    char unknown[0x20];
    unsigned int flags;
    char unknown24[0x15];
    unsigned char enabled;
};

extern struct Widget D_0026BC00;
extern const unsigned char *D_001950B4;
extern unsigned char D_0026BB50;
extern unsigned int D_001950E8;
extern char *D_001A42AC;
extern char D_001BC650[];

extern int func_09C2F0(int id, int *bounds, float offset);
extern int func_096208(int *bounds);
extern int func_096238(char *bounds);
extern int func_096268(int *bounds);
extern int func_096320(int *bounds);
extern void func_098FC8(struct Widget *, short x, short y, short width, short height, int color);
extern char *func_094BB8(int);
extern void func_0BD3D0(void);
extern void func_1100C0(int, char *, char *);

void func_0CE610(void)
{
    struct Widget *widget;
    int bounds[4];
    short x, y, width, height;
    unsigned int count;
    unsigned int i;
    const unsigned char *flags;
    char *first_table;

    func_09C2F0(0x269, bounds, 0.0f);
    widget = &D_0026BC00;
    x = func_096208(bounds);
    y = func_096238((char *)bounds);
    width = func_096268(bounds);
    height = func_096320(bounds);
    func_098FC8(widget, x, y, width, height, 0x40602020);
    widget->flags |= 0x840;
    widget->enabled = 0;

    flags = D_001950B4 + 0x8c0;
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
    D_001950E8 = count;
    D_0026BB50 = count;

    first_table = func_094BB8(0);
    D_001A42AC = func_094BB8(1) + 0x8000;
    func_0BD3D0();
    func_1100C0(0, D_001BC650, first_table);
}
