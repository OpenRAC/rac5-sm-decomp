/* USA LEVEL_19.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0CE610.c
   (LEVEL_01.REL 0x0CE610, matched in PR #476), placed at 0x0BD5E8. Calls and data
   use this module's local addresses. */
struct Widget {
    char unknown[0x20];
    unsigned int flags;
    char unknown24[0x15];
    unsigned char enabled;
};

extern struct Widget D_0027AA80;
extern const unsigned char *D_001A2C34;
extern unsigned char D_0027A9D0;
extern unsigned int D_001A2C68;
extern char *D_001B1E2C;
extern char D_001CA3D0[];

extern int func_09C688(int id, int *bounds, float offset);
extern int func_0965A0(int *bounds);
extern int func_0965D0(char *bounds);
extern int func_096600(int *bounds);
extern int func_0966B8(int *bounds);
extern void func_099360(struct Widget *, short x, short y, short width, short height, int color);
extern char *func_094F50(int);
extern void func_0BD768(void);
extern void func_1111E8(int, char *, char *);

void func_0CE610(void)
{
    struct Widget *widget;
    int bounds[4];
    short x, y, width, height;
    unsigned int count;
    unsigned int i;
    const unsigned char *flags;
    char *first_table;

    func_09C688(0x269, bounds, 0.0f);
    widget = &D_0027AA80;
    x = func_0965A0(bounds);
    y = func_0965D0((char *)bounds);
    width = func_096600(bounds);
    height = func_0966B8(bounds);
    func_099360(widget, x, y, width, height, 0x40602020);
    widget->flags |= 0x840;
    widget->enabled = 0;

    flags = D_001A2C34 + 0x8c0;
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
    D_001A2C68 = count;
    D_0027A9D0 = count;

    first_table = func_094F50(0);
    D_001B1E2C = func_094F50(1) + 0x8000;
    func_0BD768();
    func_1111E8(0, D_001CA3D0, first_table);
}
