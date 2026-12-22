/* RAC5 role
 * Symbol: func_0B70B8
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the active message panel unless it is hidden. It draws the
 *   panel background, then the caption of the current layout in white, and
 *   when no choice has been made it adds one or two button captions: a single
 *   centred one for button sets 1 and 2, a left and a right one for sets 3 to
 *   6. Positions come from the layout slots plus a common offset.
 * Evidence: The layout rows in D_0015B308 give the slot numbers passed to
 *   func_08EFD0, func_088F48 returns the centre of a slot rectangle and
 *   func_08B310, func_08A420 and func_08B9C0 draw text at a position with two
 *   scales. D_0015B2D8 selects the button set. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x0B70B8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x0B70B8 */
typedef struct Row {
    int panel;
    int caption;
    int unused_08;
    int leftSlot;
    int singleSlot;
    int rightSlot;
} Row;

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
    unsigned short r[8];

    if (D_0015B2F4 != 0) return;
    func_086B48(D_00244900);
    func_089748(2, 0);
    if (D_0015B2D4 == 0) return;
    func_0AA660(0x14);
    func_08F200(D_0015B308[D_0015B300].panel, 0xEF, 0x87, D_0015B308[D_0015B300].caption, 0xFFFFFFFF, 0.0f);
    func_089568(0xFFFFFFFF);
    func_08BDC8(D_00244938);
    if (D_0015B2E0 != 0) return;
    switch (D_0015B2D8) {
    case 2:
        func_08EFD0(D_0015B308[D_0015B300].singleSlot, r, 0.0f);
        func_08B310(func_088F48(r), r[6] + D_0015B2D0, D_0015B2EC, 0.9f, 0.9f);
        break;
    case 1:
        func_08EFD0(D_0015B308[D_0015B300].singleSlot, r, 0.0f);
        func_08B310(func_088F48(r), r[6] + D_0015B2D0, D_0015B2E8, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        func_08EFD0(D_0015B308[D_0015B300].leftSlot, r, 0.0f);
        func_08A420(r[0] + D_0015B2CC, r[6] + D_0015B2D0, D_0015B2E8, 0.9f, 0.9f);
        func_08EFD0(D_0015B308[D_0015B300].rightSlot, r, 0.0f);
        func_08B9C0(r[4] + D_0015B2CC, r[6] + D_0015B2D0, D_0015B2EC, 0.9f, 0.9f);
        break;
    }
}
