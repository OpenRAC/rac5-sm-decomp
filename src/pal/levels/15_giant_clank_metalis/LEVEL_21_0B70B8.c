/* RAC5 role
 * Symbol: func_0B70B8
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the panel and its captions, shrinking paired labels
 *   when space is limited.
 * Evidence: The combined width is compared with the slot span minus
 *   four. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0B7E70
 */
typedef struct Row {
    int panel;
    int caption;
    int unused_08;
    int leftSlot;
    int singleSlot;
    int rightSlot;
} Row;

extern int sprintf(char *, const char *, ...);
extern unsigned int func_08A140(char *text);
extern const char D_PAL_L21_0016A890[];
extern int D_0015B2F4;
extern int D_0015B2D4;
extern int D_0015B2E0;
extern unsigned int D_0015B2D8;
extern int D_0015B300;
extern Row D_0015B308[];
extern unsigned short D_0015B2CC;
extern unsigned short D_0015B2D0;
extern char *D_0015B2E8;
extern char *D_0015B2EC;
extern char D_00244900[];
extern char D_00244938[];

extern void func_086B48(void *p);
extern void func_089748(int mode, float *offsets);
extern void func_0AA660(int a);
extern void func_08F200(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_089568(unsigned int a);
extern void func_08BDC8(void *p);
extern int func_08EFD0(int a, unsigned short *r, float f);
extern int func_088F48(unsigned short *r);
extern void func_08B310(short x, short y, char *text, float sx, float sy);
extern void func_08A420(short x, short y, char *text, float sx, float sy);
extern void func_08B9C0(short x, short y, char *text, float sx, float sy);

void func_0B70B8(void)
{
    union Bounds { unsigned int edge[4]; unsigned short half[8]; } left, right;
    char text[512];
    float scale;
    unsigned int available;

    if (D_0015B2F4 != 0) return;
    func_086B48(D_00244900);
    func_089748(2, 0);
    if (D_0015B2D4 == 0) return;
    func_0AA660(0x10);
    func_08F200(D_0015B308[D_0015B300].panel, 0xEF, 0x87, D_0015B308[D_0015B300].caption, 0xFFFFFFFF, 0.0f);
    func_089568(0xFFFFFFFF);
    func_08BDC8(D_00244938);
    if (D_0015B2E0 != 0) return;
    switch (D_0015B2D8) {
    case 2:
        func_08EFD0(D_0015B308[D_0015B300].singleSlot, left.half, 0.0f);
        func_08B310(func_088F48(left.half), left.half[6] + D_0015B2D0, D_0015B2EC, 0.9f, 0.9f);
        break;
    case 1:
        func_08EFD0(D_0015B308[D_0015B300].singleSlot, left.half, 0.0f);
        func_08B310(func_088F48(left.half), left.half[6] + D_0015B2D0, D_0015B2E8, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        scale = 0.9f;
        func_08EFD0(D_0015B308[D_0015B300].leftSlot, left.half, 0.0f);
        func_08EFD0(D_0015B308[D_0015B300].rightSlot, right.half, 0.0f);
        available = right.edge[2] - left.edge[0] - 4;
        sprintf(text, D_PAL_L21_0016A890, D_0015B2E8, D_0015B2EC);
        if (available < func_08A140(text))
            scale = 0.7f;
        func_08A420(left.half[0] + D_0015B2CC, left.half[6] + D_0015B2D0, D_0015B2E8, scale, scale);
        func_08EFD0(D_0015B308[D_0015B300].rightSlot, left.half, 0.0f);
        func_08B9C0(right.half[4] + D_0015B2CC, right.half[6] + D_0015B2D0, D_0015B2EC, scale, scale);
        break;
    }
}
