/* USA LEVEL_01.REL:0x0C1AA8. Retained C hypothesis.
 * GNU EE (pinned, gnu-ee-trial) links 1568 bytes against 1580.
 * First differing word at +0x10 in the linked body.
 * Reopen with the two rectangle lifetimes and the two-column layout loop
 * ordered from their original stack and register spans.
 */
typedef struct {
    int left, top, right, bottom;
} MenuRect;

typedef struct {
    char pad[0x10];
    int title, description, icon;
} ItemText;

typedef struct {
    char pad[0x14];
    char *text;
} ScrollText;

extern int D_001FEE58, D_001FEE5C, D_001FEE60, D_001FEE64;
extern unsigned char D_001FEE6C;
extern char D_001FEE78[], D_001FEEA0[];
extern int D_001FEEC8[2][4];
extern int D_00235238;
extern ScrollText D_00328F30;

extern int func_0AE658(unsigned int, int);
extern void func_0AEAA8(int, unsigned int, float);
extern unsigned int func_0B2AB8(char *);
extern void func_0A8C90(unsigned int);
extern void func_0AF400(int, int, int, int, unsigned int, float, float, float, float);
extern void func_0A8CA0(int);
extern int func_0AE708(int, void *, float);
extern int func_0A8680(void *);
extern char *func_1324B0(int);
extern void func_0AA790(int, int, char *);
extern void func_0AB0F8(int, int, char *, float, float);
extern void func_0A9B58(int, int, char *, float, float);
extern void func_0AAA48(int, int, char *, float, float);
extern int func_024EC8(int, int);
extern int func_024EF0(int, int);
struct GadgetRecord;
extern struct GadgetRecord *func_0245C8(unsigned int, int);
extern int func_024628(int, int);
extern char *func_024670(unsigned int, int);
extern char *strncpy(char *, const char *, unsigned int);
extern void func_132300(unsigned char *, unsigned int);
extern void func_0A98C0(int, int, char *);
extern void func_0AB500(void *);
extern void func_0AD550(int, void *, unsigned int);
extern void func_0C0F50(void);

void func_0C1AA8(void)
{
    MenuRect rect, status_rect;
    char title[256];
    ItemText *item;
    char *text;
    unsigned int page, slot;
    unsigned int color;
    int selected_panel, other_panel, selected_item, id, data, status;
    short x, y;

    if (D_001FEE5C == 0)
        selected_panel = D_001FEE58 + 0x3df;
    else
        selected_panel = D_001FEE58 + 0x3e3;
    other_panel = D_001FEE60 + 4 * D_001FEE64 + 1000;
    selected_item = D_001FEEC8[D_001FEE5C][D_001FEE58];

    func_0AE658(0x3dc, D_001FEE6C);
    for (slot = 0; slot < 4; ++slot) {
        func_0AE658(slot + 0x3df, D_001FEE6C ^ 1);
        func_0AE658(slot + 0x3e3, D_001FEE6C ^ 1);
    }
    func_0AE658(selected_panel, 0);
    if (D_001FEE6C)
        func_0AE658(0x53c, 0);
    func_0AEAA8(0x31, 0xffffffff, 0.0f);
    func_0AE658(0x53c, 1);
    func_0AE658(selected_panel, 1);
    if (!D_001FEE6C) {
        func_0A8C90(func_0B2AB8(D_001FEE78));
        func_0AF400(selected_panel, 4, 0, 0, 0xffffffff, 1.0f, 1.0f, 0.0f, 0.0f);
    }

    func_0A8CA0(-1);
    func_0AE708(0x1e6, &rect, 0.0f);
    x = (short)func_0A8680(&rect);
    y = (short)rect.bottom;
    text = func_1324B0(0x1c0);
    func_0AA790(x, y, text);

    func_0AE708(0x1e5, &rect, 0.0f);
    x = (short)rect.right;
    y = (short)rect.bottom;
    text = func_1324B0(0x1ca);
    func_0AB0F8(x, y, text, 1.0f, 1.0f);

    func_0AE708(0x1e4, &rect, 0.0f);
    x = (short)rect.left;
    y = (short)rect.bottom;
    text = func_1324B0(0x1c7);
    func_0A9B58(x, y, text, 1.0f, 1.0f);

    if (!selected_item || !func_024EC8(selected_item, -1) || func_024EF0(selected_item, -1))
        func_0A8CA0(0xff808080);
    func_0AE708(0x1e2, &rect, 0.0f);
    x = (short)func_0A8680(&rect);
    y = (short)rect.bottom;
    text = func_1324B0(0x1c8);
    func_0AAA48(x, y, text, 1.0f, 1.0f);
    func_0A8CA0(-1);

    if (!selected_item || !func_024EC8(selected_item, -1) || func_024EF0(selected_item, -1)
        || func_0245C8(selected_item, -1))
        func_0A8CA0(0xff808080);
    func_0AE708(0x1e3, &rect, 0.0f);
    x = (short)rect.left;
    y = (short)rect.bottom;
    text = func_1324B0(0x1c6);
    func_0A9B58(x, y, text, 1.0f, 1.0f);
    func_0A8CA0(-1);

    if (selected_item && func_024EC8(selected_item, -1) && !func_024EF0(selected_item, -1)) {
        data = func_024628(selected_item, D_00235238);
        item = (ItemText *)func_024670(selected_item, -1);
        if (data && item) {
            func_0AE708(0x1e8, &rect, 0.0f);
            text = func_1324B0(item->title);
            strncpy(title, text, sizeof(title));
            func_132300((unsigned char *)title, 0x40);
            func_0A98C0((short)rect.left, (short)rect.bottom, title);
            if (D_001FEE6C) {
                D_00328F30.text = func_1324B0(item->description);
                func_0AB500(&D_00328F30);
            }
        }

        func_0B2AB8(D_001FEEA0);
        func_0AE708(0x1e0, &status_rect, 0.0f);
        status = func_0245C8(selected_item, -1) ? 0x304 : 0x303;
        x = (short)func_0A8680(&status_rect);
        y = (short)status_rect.bottom;
        text = func_1324B0(status);
        func_0AA790(x, y, text);
    }

    if (!D_001FEE6C) {
        for (page = 0; page < 2; ++page) {
            for (slot = 0; slot < 4; ++slot) {
                id = D_001FEEC8[page][slot];
                if (id && (item = (ItemText *)func_024670(id, -1)) &&
                    func_024EC8(id, -1) && !func_024EF0(id, -1)) {
                    func_0AE708(0x1d8 + page * 4 + slot, &rect, 0.0f);
                    func_0AD550(item->icon, &rect, 0xffffffff);
                }
            }
        }
        if (D_001FEE60 >= 0) {
            func_0AE658(other_panel, 1);
            color = func_0B2AB8(D_001FEEA0);
            func_0AF400(other_panel, 2, 0, 0, color, 1.0f, 1.0f, 0.0f, 0.0f);
            func_0AE658(other_panel, 0);
        }
    }

    func_0C0F50();
}
