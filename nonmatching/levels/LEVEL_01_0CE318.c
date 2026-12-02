/*
 * USA LEVEL_01.REL, func_0CE318.
 * 756 retail bytes, 748 linked bytes, first difference at +0x18.
 * Reopen when the renderer argument order and control flow between the four sprintf sites are confirmed.
 */

struct Rect {
    short left;
    char pad02[6];
    short right;
    char pad0a[2];
    short bottom;
    char pad0e[2];
};

struct Row {
    char pad00[0xd4];
    int title;
    int description;
    int show_marker;
};

struct Frame {
    char pad00[0x14];
    char *title;
};

extern char D_00214308[];
extern char D_0032C3C0[];
extern unsigned char D_0032C7D0;
extern char D_0032C7D8[];
extern struct Frame D_0032C880;
extern struct Row *D_00202E00;

extern void func_0AEAA8(float, unsigned int, unsigned int);
extern int func_0AE708(float, unsigned int, struct Rect *);
extern int func_0A8680(struct Rect *);
extern char *func_1324B0(int);
extern void func_0AA790(short, short, const char *);
extern void func_0AB0F8(float, float, short, short, const char *);
extern void func_0A9B58(float, float, short, short, const char *);
extern void func_0A8CB0(unsigned char);
extern void func_0BA460(void *);
extern int sprintf(char *, const char *, ...);
extern void func_0A98C0(short, short, const char *);
extern struct Row *func_0BA408(void *);
extern int func_028290(void);
extern void func_0AB4C8(struct Frame *);
extern void func_0A8CA0(int);
extern void func_0AB500(struct Frame *);
extern void func_0AAEA0(short, short, const char *);
extern int func_134158(unsigned int, struct Rect *, unsigned int);

void func_0CE318(void)
{
    char count[16];
    struct Rect rect;
    struct Row *row;
    short x;
    short y;
    char *text;
    int amount;

    func_0AEAA8(0.0f, 0x40, 0xffffffffU);
    func_0AE708(0.0f, 0x26f, &rect);
    x = func_0A8680(&rect);
    y = rect.bottom;
    text = func_1324B0(0x2ce);
    func_0AA790(x, y, text);

    func_0AE708(0.0f, 0x271, &rect);
    x = rect.right;
    y = rect.bottom;
    text = func_1324B0(0x1ca);
    func_0AB0F8(0.9f, 0.9f, x, y, text);

    func_0AE708(0.0f, 0x26a, &rect);
    y = rect.bottom;
    x = rect.left;
    text = func_1324B0(0x2ca);
    func_0A9B58(0.9f, 0.9f, x, y, text);

    func_0A8CB0(0);
    func_0BA460(D_0032C7D8);
    func_0A8CB0(1);
    func_0AE708(0.0f, 0x26e, &rect);
    sprintf(count, D_00214308, D_0032C7D0, 25);
    func_0A98C0(rect.left, rect.bottom, count);

    row = func_0BA408(D_0032C7D8);
    if (row == 0)
        return;

    if (row->title == 0xfdf) {
        if (func_028290()) {
            text = func_1324B0(0xfdf);
            sprintf(D_0032C3C0, text, 0x3b6);
        } else {
            text = func_1324B0(0xfdf);
            amount = 0x258;
            goto format_lower_price;
        }
    } else if (row->title == 0xfe5) {
        if (func_028290()) {
            text = func_1324B0(0xfe5);
            sprintf(D_0032C3C0, text, 0x79e);
        } else {
            text = func_1324B0(0xfe5);
            amount = 0x5ff;
format_lower_price:
            sprintf(D_0032C3C0, text, amount);
        }
    } else {
        D_0032C880.title = func_1324B0(row->title);
        goto draw;
    }
    D_0032C880.title = D_0032C3C0;

draw:
    if (D_00202E00 != row) {
        func_0AB4C8(&D_0032C880);
        D_00202E00 = row;
    }
    func_0A8CA0(-1);
    func_0AB500(&D_0032C880);
    func_0AE708(0.0f, 0x26c, &rect);
    x = rect.right;
    y = rect.bottom;
    text = func_1324B0(row->description);
    func_0AAEA0(x, y, text);
    if (row->show_marker) {
        func_0AE708(0.0f, 0x270, &rect);
        func_134158(0, &rect, 0xffffffffU);
    }
}
