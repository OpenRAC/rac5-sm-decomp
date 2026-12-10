/* USA LEVEL_06.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0CE610.c
   (LEVEL_01.REL 0x0CE610, matched in PR #476), placed at 0x0C8F10. Calls and data
   use this module's local addresses. */
struct Widget {
    char unknown[0x20];
    unsigned int flags;
    char unknown24[0x15];
    unsigned char enabled;
};

extern struct Widget D_00319600;
extern const unsigned char *D_001E2EAC;
extern unsigned char D_00319550;
extern unsigned int D_001E2EBC;
extern char *D_001F1CFC;
extern char D_00203190[];

extern int func_0A8ED8(int id, int *bounds, float offset);
extern int func_0A2E50(int *bounds);
extern int func_0A2E80(char *bounds);
extern int func_0A2EB0(int *bounds);
extern int func_0A2F68(int *bounds);
extern void func_0A5BB0(struct Widget *, short x, short y, short width, short height, int color);
extern char *func_0A0BB0(int);
extern void func_0C9090(void);
extern void func_12A4A8(int, char *, char *);

void func_0CE610(void)
{
    struct Widget *widget;
    int bounds[4];
    short x, y, width, height;
    unsigned int count;
    unsigned int i;
    const unsigned char *flags;
    char *first_table;

    func_0A8ED8(0x269, bounds, 0.0f);
    widget = &D_00319600;
    x = func_0A2E50(bounds);
    y = func_0A2E80((char *)bounds);
    width = func_0A2EB0(bounds);
    height = func_0A2F68(bounds);
    func_0A5BB0(widget, x, y, width, height, 0x40602020);
    widget->flags |= 0x840;
    widget->enabled = 0;

    flags = D_001E2EAC + 0x8c0;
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
    D_001E2EBC = count;
    D_00319550 = count;

    first_table = func_0A0BB0(0);
    D_001F1CFC = func_0A0BB0(1) + 0x8000;
    func_0C9090();
    func_12A4A8(0, D_00203190, first_table);
}
