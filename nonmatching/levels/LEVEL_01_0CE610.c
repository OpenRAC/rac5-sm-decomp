/* USA LEVEL_01.REL:0x0CE610, 344 bytes. Initializes the widget, counts unlock bits in six bytes of save state, and builds its list.
 * Pinned GCC -O2 -G0 with GNU EE as and SN ld: 344 linked bytes,
 * 4 differing words by position, first differing byte +0xF0.
 * Reopen when the next source hypothesis can be tested. Recover the unlock-byte and word stores around the first 0A63E0 call from a matched sibling.
 */

struct Widget {
    char unknown[0x20];
    unsigned int flags;
    char unknown24[0x15];
    unsigned char enabled;
};

extern struct Widget D_0032C880;
extern const unsigned char *D_001F3FAC;
extern unsigned char D_0032C7D0;
extern unsigned int D_001F3FBC;
extern char *D_00202DFC;
extern char D_00214310[];

extern int func_0AE708(int id, int *bounds, float offset);
extern int func_0A8680(int *bounds);
extern int func_0A86B0(char *bounds);
extern int func_0A86E0(int *bounds);
extern int func_0A8798(int *bounds);
extern void func_0AB3E0(struct Widget *, short x, short y, short width, short height, int color);
extern char *func_0A63E0(int);
extern void func_0CE790(void);
extern void func_133DD8(int, char *, char *);

void func_0CE610(void)
{
    struct Widget *widget;
    int bounds[4];
    short x, y, width, height;
    unsigned int count;
    unsigned int i;
    const unsigned char *flags;
    char *first_table;

    func_0AE708(0x269, bounds, 0.0f);
    widget = &D_0032C880;
    x = func_0A8680(bounds);
    y = func_0A86B0((char *)bounds);
    width = func_0A86E0(bounds);
    height = func_0A8798(bounds);
    func_0AB3E0(widget, x, y, width, height, 0x40602020);
    widget->flags |= 0x840;
    widget->enabled = 0;

    flags = D_001F3FAC + 0x8c0;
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
    D_0032C7D0 = count;
    D_001F3FBC = count;

    first_table = func_0A63E0(0);
    D_00202DFC = func_0A63E0(1) + 0x8000;
    func_0CE790();
    func_133DD8(0, D_00214310, first_table);
}
