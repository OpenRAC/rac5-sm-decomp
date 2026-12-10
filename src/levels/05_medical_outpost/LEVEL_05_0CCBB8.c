/* USA LEVEL_05.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0CE610.c
   (LEVEL_01.REL 0x0CE610, matched in PR #476), placed at 0x0CCBB8. Calls and data
   use this module's local addresses. */
struct Widget {
    char unknown[0x20];
    unsigned int flags;
    char unknown24[0x15];
    unsigned char enabled;
};

extern struct Widget D_00318740;
extern const unsigned char *D_001E332C;
extern unsigned char D_00318690;
extern unsigned int D_001E333C;
extern char *D_001F217C;
extern char D_00203210[];

extern int func_0ACCC8(int id, int *bounds, float offset);
extern int func_0A6C40(int *bounds);
extern int func_0A6C70(char *bounds);
extern int func_0A6CA0(int *bounds);
extern int func_0A6D58(int *bounds);
extern void func_0A99A0(struct Widget *, short x, short y, short width, short height, int color);
extern char *func_0A49A0(int);
extern void func_0CCD38(void);
extern void func_12F750(int, char *, char *);

void func_0CE610(void)
{
    struct Widget *widget;
    int bounds[4];
    short x, y, width, height;
    unsigned int count;
    unsigned int i;
    const unsigned char *flags;
    char *first_table;

    func_0ACCC8(0x269, bounds, 0.0f);
    widget = &D_00318740;
    x = func_0A6C40(bounds);
    y = func_0A6C70((char *)bounds);
    width = func_0A6CA0(bounds);
    height = func_0A6D58(bounds);
    func_0A99A0(widget, x, y, width, height, 0x40602020);
    widget->flags |= 0x840;
    widget->enabled = 0;

    flags = D_001E332C + 0x8c0;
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
    D_001E333C = count;
    D_00318690 = count;

    first_table = func_0A49A0(0);
    D_001F217C = func_0A49A0(1) + 0x8000;
    func_0CCD38();
    func_12F750(0, D_00203210, first_table);
}
