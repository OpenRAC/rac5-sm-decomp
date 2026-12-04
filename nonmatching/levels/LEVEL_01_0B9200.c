/* USA LEVEL_01.REL [0x0B9200, 0x0B9478).
 * pinned/gnu-ee-trial. Linked body 580 B, retail body 632 B.
 * 157 differing words, first difference +0x0.
 * -quiet -O2 -G0. 20 reviewed placements.
 * Recover the original halfword reload and store ordering and the duplicated threshold
 * compare.
 */
struct Rect {
    int left, top, right, bottom;
};

struct TextOverlay {
    int left, top, right, bottom;
    short left_margin, right_margin;
    char *text;
    unsigned char pad_18[8];
    unsigned int flags;
    unsigned char pad_24[0x30];
};

extern unsigned int D_001FC828[];
extern int D_001FC9C0[];
extern int D_001FC9C8[];
extern int D_001FC9D0[];
extern char D_00328748[][256];
extern struct TextOverlay D_00328948[];
extern struct Rect D_003289F0[];

extern int func_0A9878(const char *);
extern int func_0B91F0(unsigned int);
extern int func_0AE708(int, void *, float);
extern int func_0A8680(void *);
extern int func_0A86B0(char *);
extern int func_0A86E0(int *);
extern int func_0A8798(int *);
extern void func_0AB3E0(struct TextOverlay *, short, short, short, short, int);
extern void func_0AB4F0(char *, int);

void func_0B9200(int index)
{
    struct TextOverlay *overlay;
    struct Rect *rect;
    short x, y, width, height;
    unsigned int length;
    unsigned int half;

    length = func_0A9878(D_00328748[index]);
    D_001FC828[index] = length;
    switch (func_0B91F0(length + 8)) {
    case 1:
        D_001FC9C0[index] = 0x4a6;
        D_001FC9C8[index] = 0x4a8;
        D_001FC9D0[index] = 0x7a;
        D_001FC828[index] = 248;
        break;
    case 0:
    default:
        D_001FC9C0[index] = 0x4a5;
        D_001FC9C8[index] = 0x4a7;
        D_001FC9D0[index] = 0x79;
        break;
    }

    rect = &D_003289F0[index];
    func_0AE708(D_001FC9D0[index], rect, 0.0f);
    overlay = &D_00328948[index];
    x = func_0A8680(rect);
    y = func_0A86B0((char *)rect);
    width = func_0A86E0(&rect->left);
    height = func_0A8798(&rect->left);
    func_0AB3E0(overlay, x, y, width, height, 0x60402020);

    overlay->right_margin = 4;
    overlay->left_margin = 4;
    overlay->text = D_00328748[index];
    length = D_001FC828[index];
    overlay->flags |= 3;
    half = (length + 1) >> 1;
    overlay->left = 240 - overlay->left_margin - half;
    overlay->right = 240 + overlay->right_margin + half;
    if (length & 1)
        overlay->right++;
    func_0AB4F0((char *)overlay, -rect->bottom);
}
