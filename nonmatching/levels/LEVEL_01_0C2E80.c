/* USA LEVEL_01.REL:0x0C2E80. Retained C hypothesis.
 * GNU EE (pinned, gnu-ee-trial) links 1492 bytes against 1596.
 * First differing word at +0x4 in the linked body.
 * Reopen when the relocated name resolver and the selected-image interpolation
 * schedule are bounded and compared at each placement.
 */
typedef struct {
    int left, top, right, bottom;
} MenuRect;

typedef struct {
    char pad[0xd0];
    int id;
} MenuEntry;

typedef struct {
    MenuEntry **items;
    unsigned int count;
} Menu;

typedef struct {
    int unknown, message, flags, kind;
} Description;

typedef struct {
    char pad[0x14];
    char *text;
} ScrollText;

typedef struct {
    void *image;
    int flags;
} ImageSlot;

typedef struct {
    char pad[0x10];
    ImageSlot images[0];
} ImageSet;

typedef struct {
    unsigned short x, y, size, image;
} ImagePosition;

extern unsigned char D_001FF000;
extern int D_001FF004;
extern Menu D_00329080;
extern ScrollText D_00329128;
extern ImageSet *D_0032917C;
extern void *D_001FEF7C;
extern int D_001FEF74, D_001FEF68, D_001FEF6C, D_001FEF70;
extern int D_001FEF5C, D_001FEF60, D_001FEF64;
extern short D_001FEF3C, D_001FEF40, D_001FEF4C, D_001FEF50;
extern unsigned short D_001FEF44, D_001FEF48, D_001FEF54, D_001FEF58;
extern ImagePosition D_001FEFA8[];
extern char D_00212CB8[], D_00212CC0[];

extern int func_0BA408(void *);
extern void func_0BA460(void *);
extern void func_0AEAA8(int, unsigned int, float);
extern int func_0AE708(int, void *, float);
extern char *func_1324B0(int);
extern void func_0A9B58(int, int, char *, float, float);
extern void func_0AB0F8(int, int, char *, float, float);
extern int func_0A8680(void *);
extern int func_0A86B0(char *);
extern void func_0AA790(int, int, char *);
extern void func_0AAEA0(int, int, char *);
extern void func_0A9400(void);
extern void func_0A90A8(void);
extern int func_028330(int);
extern int func_028350(unsigned int);
extern void func_0AD550(int, void *, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_0AD1F8(void *, short, short, short, short, int);
extern char *func_131F48(int, int);
extern Description *func_01BE60(int);
extern void func_0AB500(void *);
extern void func_0A5850(short, short, unsigned int, short, short, unsigned int, short, short, unsigned int);
extern void func_0A0908(int);

void func_0C2E80(void)
{
    MenuRect rect;
    char counter[32];
    MenuEntry *entry;
    Description *description;
    ImageSet *set;
    ImagePosition *pos;
    char *text;
    unsigned int i, size;
    int current, total, active_id, id, x, y;
    short x0, y0, mid_top, mid_bottom;
    void *image;

    if (D_001FF000)
        return;

    entry = (MenuEntry *)func_0BA408(&D_00329080);
    func_0AEAA8(0x32, 0xffffffff, 0.0f);

    func_0AE708(500, &rect, 0.0f);
    y0 = rect.bottom;
    text = func_1324B0(0x223);
    func_0A9B58((short)rect.left, y0, text, 0.75f, 0.75f);

    func_0AE708(499, &rect, 0.0f);
    x0 = rect.right;
    y0 = rect.bottom;
    text = func_1324B0(0x1ca);
    func_0AB0F8(x0, y0, text, 0.75f, 0.75f);

    func_0AE708(0x1f0, &rect, 0.0f);
    x0 = func_0A8680(&rect);
    y0 = rect.bottom;
    text = func_1324B0(0x24e);
    func_0AA790(x0, y0, text);

    func_0A9400();
    func_0A90A8();
    func_0BA460(&D_00329080);
    if (entry && (total = func_028330(entry->id))) {
        current = func_028350(entry->id);
        func_0AE708(0x1f2, &rect, 0.0f);
        func_0AD550(7, &rect, 0xffffffff);
        sprintf(counter, D_00212CB8, current, total);
        func_0AE708(0x1f1, &rect, 0.0f);
        x0 = func_0A8680(&rect);
        y0 = func_0A86B0((char *)&rect);
        func_0AA790(x0, y0, counter);
    }
    if (D_001FEF74)
        func_0AD1F8(D_001FEF7C, D_001FEF4C, D_001FEF50, D_001FEF54, D_001FEF58, D_001FF004);

    if (entry) {
        func_0AE708(0x1eb, &rect, 0.0f);
        x0 = rect.right;
        y0 = rect.bottom;
        text = func_131F48(entry->id, 0);
        func_0AAEA0(x0, y0, text);
        description = func_01BE60(entry->id);
        if (description && description->kind == 2) {
            D_00329128.text = func_1324B0(description->message);
            func_0AB500(&D_00329128);
        } else {
            if (description && description->kind == 1)
                text = D_00212CC0;
            else if (description && description->kind == 3)
                text = func_1324B0(0x307);
            else
                text = func_1324B0(0x308);
            func_0AE708(0x1ee, &rect, 0.0f);
            x0 = func_0A8680(&rect);
            y0 = func_0A86B0((char *)&rect);
            func_0AA790(x0, y0, text);
        }
    }

    set = D_0032917C;
    if (!set)
        return;
    if (set->images[0].image)
        func_0AD1F8(set->images[0].image, D_001FEF3C, D_001FEF40,
                    D_001FEF44, D_001FEF48, D_001FF004);

    active_id = -1;
    for (i = 0; i < D_00329080.count; ++i) {
        id = D_00329080.items[i]->id - 1;
        pos = &D_001FEFA8[id];
        image = set->images[pos->image].image;
        if (image) {
            if (id == D_001FEF68)
                active_id = id;
            else
                func_0AD1F8(image, pos->x, pos->y, pos->size, pos->size, D_001FF004);
        }
    }

    if (active_id != -1) {
        pos = &D_001FEFA8[active_id];
        x0 = pos->x;
        y0 = pos->y;
        size = pos->size + (int)(((unsigned int)D_001FEF64 - pos->size) * D_001FEF6C) / D_001FEF70;
        y = pos->y + (int)(((unsigned int)D_001FEF60 - pos->y) * D_001FEF6C) / D_001FEF70;
        x = pos->x + (int)(((unsigned int)D_001FEF5C - pos->x) * D_001FEF6C) / D_001FEF70;
        mid_top = y - (size >> 3);
        mid_bottom = y + (size >> 3);

        func_0A5850(x0, y0, 0x30ffffff, x, y - (size >> 2), 0xffffff,
                    x, mid_top, 0xffffffff);
        func_0A5850(pos->x, pos->y, 0x30ffffff, x, mid_top, 0xffffffff,
                    x, mid_bottom, 0xffffffff);
        func_0A5850(pos->x, pos->y, 0x30ffffff, x, y + (size >> 2), 0xffffff,
                    x, mid_bottom, 0xffffffff);
        func_0A0908(9);
        func_0AD1F8(set->images[pos->image].image, x, y, size, size, D_001FF004);
    }
}
