/* USA LEVEL_01.REL:0x0CFD30. Retained C hypothesis.
 * GNU EE (pinned, gnu-ee-trial) links 2404 bytes against 2552.
 * First differing word at +0x0 in the linked body.
 * Reopen when the fourth argument selection is proven for the five related
 * poses and the two text-buffer lifetimes can be tied to the original stack
 * frame.
 */
typedef struct {
    int left, top, right, bottom;
} MenuRect;

typedef struct {
    char pad[0x14];
    int id;
} Selection;

typedef struct {
    char pad[0x10];
    int name, description;
} ItemText;

typedef struct {
    char pad[0x14];
    char *text;
} ScrollText;

typedef struct {
    char pad[0x1c68];
    unsigned int balance;
} Profile;

struct ItemMenu;
extern struct ItemMenu D_0032C9A0;
extern ScrollText D_0032CA08;
extern Selection *D_002045B0;
extern Profile *D_001F3FAC;
extern float D_0020349C, D_002045AC;
extern int D_002045A8;
extern unsigned int D_00203490;
extern int D_00203494;
extern unsigned char D_0020348C, D_00203498, D_0020349A;
extern char D_00214460[], D_00235140[];

extern void func_0A8CA0(int);
extern Selection *func_0D83F8(struct ItemMenu *);
extern int func_0AE708(int, void *, float);
extern int func_0A86B0(char *);
extern void func_0AF400(int, int, int, int, unsigned int, float, float, float, float);
extern int func_0AE658(unsigned int, int);
extern int func_0A86E0(int *);
extern void func_0A9128(unsigned short *);
extern void func_0AEAA8(int, unsigned int, float);
extern void func_0D1000(void);
extern char *func_1324B0(int);
extern char *strncpy(char *, const char *, unsigned int);
extern void func_132280(unsigned char *, unsigned int);
extern int func_0A8680(void *);
extern void func_0AAA48(short, short, const unsigned char *, float, float);
extern int func_0CF4E0(Selection *);
extern int func_0CF4A0(Selection *);
extern int func_0CF4C0(Selection *);
extern char *func_024670(unsigned int, int);
extern void func_0AB4C8(void *);
extern void func_0AB500(void *);
extern int func_0BBD30(void);
extern void func_0AA790(int, int, char *);
extern void func_0D8C48(struct ItemMenu *);
extern void func_0A90A8(void);
extern void func_0AC4B0(short, short, short, short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_0A98C0(int, int, char *);
extern void func_0AD550(int, void *, unsigned int);
extern void func_0AAEA0(int, int, char *);
extern void func_0A8CB0(unsigned char);
extern void func_0241D0(void *, void *, int, int);
extern void func_023E08(void *, char *, int, unsigned int, int);

void func_0CFD30(void)
{
    char text[256], notice[256];
    MenuRect rect, clip, secondary;
    Selection *selected;
    ItemText *item;
    unsigned int affordable = 0;
    char *label;
    int center, width;
    short x, y;

    text[0] = 0;
    func_0A8CA0(-1);
    selected = func_0D83F8(&D_0032C9A0);
    func_0AE708(0x2c4, &rect, 0.0f);
    center = (int)D_002045AC;
    width = func_0A86B0((char *)&rect);
    func_0AF400(0x580, 1, center, width, 0xffffffff, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0AE658(0x57c, 0);
    func_0AE658(0x57d, 0);
    func_0AE658(0x580, 0);

    func_0AE708(0x2c4, &rect, 0.0f);
    clip = rect;
    clip.left = 0;
    width = func_0A86E0((int *)&rect);
    clip.right = (int)(D_002045AC - (float)width * 0.5f) + 3;
    if (D_0020349C != 1.0f)
        func_0A9128((unsigned short *)&clip);
    func_0AEAA8(0x47, 0xffffffff, 0.0f);
    if (D_0020349C == 1.0f)
        func_0D1000();

    func_0AE708(0x2b9, &rect, 0.0f);
    if (!selected) {
        func_0AE708(0x2c3, &rect, 0.0f);
        label = func_1324B0(0x20f);
        strncpy(notice, label, 255);
        func_132280((unsigned char *)notice, 32);
        x = func_0A8680(&rect);
        func_0AAA48(x, rect.bottom, (unsigned char *)notice, 1.2f, 1.2f);
    }

    if (D_0020349C == 1.0f && selected) {
        if (func_0CF4E0(selected)) {
            D_0032CA08.text = func_1324B0(0x20d);
        } else if (selected->id) {
            item = (ItemText *)func_024670(selected->id, -1);
            if (item)
                D_0032CA08.text = func_1324B0(item->description);
        }
        if (D_002045B0 != selected) {
            func_0AB4C8(&D_0032CA08);
            D_002045B0 = selected;
        }
        func_0AB500(&D_0032CA08);
    }

    if (D_0020349C != 1.0f)
        func_0A9128((unsigned short *)&clip);
    func_0AE708(0x2c6, &rect, 0.0f);
    if (func_0BBD30() == 0x12) {
        x = func_0A8680(&rect);
        y = rect.bottom;
        label = func_1324B0(0x28f);
        func_0AA790(x, y, label);
    } else {
        x = func_0A8680(&rect);
        y = rect.bottom;
        label = func_1324B0(0x1f5);
        func_0AA790(x, y, label);
    }

    func_0D8C48(&D_0032C9A0);
    func_0AE658(0x57c, 1);
    func_0AE658(0x57d, 1);
    func_0AE658(0x580, 1);
    func_0AF400(0x57d, 1, 35, 86, 0xffffffff, 1.0f, -1.0f, 0.0f, 0.0f);
    func_0AF400(0x57d, 0, 0, 0, 0xffffffff, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0A90A8();
    if (D_0020349C != 1.0f)
        func_0A9128((unsigned short *)&clip);

    if (D_002045A8 == 2) {
        func_0AC4B0(0, 0, 480, 272, 0xb0000000);
        func_0AE708(0x2b8, &secondary, 0.0f);
        x = func_0A8680(&secondary);
        y = secondary.bottom;
        label = func_1324B0(0x234);
        func_0AA790(x, y, label);
        func_0AE708(0x2b7, &secondary, 0.0f);
        if (func_0BBD30() == 0x12)
            func_0A8CA0(0xff00c896);
        label = func_1324B0(0x236);
        sprintf(notice, label, D_00203494);
        func_0A98C0((short)secondary.left, (short)secondary.bottom, notice);
    }

    if (D_00203498) {
        if (D_002045A8 == 2) {
            func_0AE708(0x2ba, &rect, 0.0f);
            if (func_0BBD30() == 0x12)
                func_0A8CA0(0xff00c896);
            label = func_1324B0(0x1ee);
            sprintf(text, D_00214460, label, (int)(D_00203490 * D_00203494));
            func_0A98C0((short)rect.left, (short)rect.bottom, text);
            affordable = D_00203490 * D_00203494 < D_001F3FAC->balance;
        } else {
            func_0AE708(0x2ba, &rect, 0.0f);
            if (func_0BBD30() == 0x12)
                func_0A8CA0(0xff00c896);
            label = func_1324B0(0x1ee);
            sprintf(text, D_00214460, label, (int)D_00203490);
            func_0A98C0((short)rect.left, (short)rect.bottom, text);
            affordable = D_00203490 < D_001F3FAC->balance;
        }
    }

    func_0AE708(0x2b6, &rect, 0.0f);
    func_0AD550(7, &rect, 0xffffffff);
    func_0A8CA0(affordable ? -1 : 0xff6060d0);
    func_0AE708(0x2bb, &rect, 0.0f);
    label = func_1324B0(500);
    sprintf(text, D_00214460, label, (int)D_001F3FAC->balance);
    func_0AAEA0((short)rect.right, (short)rect.bottom, text);
    func_0A8CA0(-1);
    func_0AE708(0x2b9, &rect, 0.0f);

    if (selected) {
        item = (ItemText *)func_024670(selected->id, -1);
        if (D_00203498) {
            func_0A8CB0(0);
            func_0AE708(0x2bd, &secondary, 0.0f);
            if (func_0CF4E0(selected)) {
                label = func_1324B0(0x20c);
                strncpy(text, label, 255);
                func_132280((unsigned char *)text, 64);
                x = func_0A8680(&secondary);
                func_0AAA48(x, secondary.bottom, (unsigned char *)text, 1.0f, 1.0f);
            } else if (func_0CF4A0(selected)) {
                func_0241D0(D_00235140, text, selected->id, 255);
                func_132280((unsigned char *)text, 64);
                x = func_0A8680(&secondary);
                func_0AAA48(x, secondary.bottom, (unsigned char *)text, 1.0f, 1.0f);
            } else if (func_0CF4C0(selected)) {
                func_023E08(D_00235140, text, selected->id, 4, 255);
                func_132280((unsigned char *)text, 64);
                func_0A8CA0(-119);
                func_0A8CB0(0);
                x = func_0A8680(&secondary);
                func_0AAA48(x, secondary.bottom, (unsigned char *)text, 1.0f, 1.0f);
                func_0A8CA0(-1);
                func_0A8CB0(1);
            } else {
                label = func_1324B0(item->name);
                strncpy(text, label, 255);
                func_132280((unsigned char *)text, 64);
                x = func_0A8680(&secondary);
                func_0AAA48(x, secondary.bottom, (unsigned char *)text, 1.0f, 1.0f);
            }
            func_0A8CB0(1);
        }

        x = rect.left;
        y = rect.bottom;
        if (D_00203498 && D_0020349A && D_0020348C) {
            label = func_1324B0(0x1cb);
            func_0A98C0(x, y, label);
        } else {
            label = func_1324B0(0x1b8);
            func_0A98C0(x, y, label);
            func_0A8CA0(0xff6060d0);
            x = (short)(rect.left + 18);
            y = rect.bottom;
            label = func_1324B0(0x1cc);
            func_0A98C0(x, y, label);
            func_0A8CA0(-1);
        }
    }

    func_0AE708(0x2b5, &rect, 0.0f);
    x = rect.right;
    y = rect.bottom;
    label = func_1324B0(D_002045A8 == 2 ? 0x218 : 0x1bd);
    func_0AAEA0(x, y, label);
    func_0A90A8();
}
