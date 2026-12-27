/* RAC5 role
 * Symbol: func_0D6A78
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the active message panel unless it is hidden. It draws the
 *   panel background, then the caption of the current layout in white, and
 *   when no choice has been made it adds one or two button captions: a single
 *   centred one for button sets 1 and 2, a left and a right one for sets 3 to
 *   6. Positions come from the layout slots plus a common offset.
 *   The combined label width selects a scale of 0.7 or 0.9.
 * Evidence: The layout rows in D_00206688 give the slot numbers passed to
 *   func_0AE708, func_0A8680 returns the centre of a slot rectangle and
 *   func_0AAA48, func_0A9B58 and func_0AB0F8 draw text at a position with two
 *   scales. D_00206658 selects the button set. The original name is not known.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0D78E0
 */

/* LEVEL_01.REL:0x0D78E0 */
typedef struct Row {
    int panel;
    int caption;
    int unused_08;
    int leftSlot;
    int singleSlot;
    int rightSlot;
} Row;

extern int sprintf(char *, const char *, ...);
extern unsigned int func_0A9878(char *text);
extern const char D_PAL_L01_00215E10[];
extern int D_00206674;
extern int D_00206654;
extern int D_00206660;
extern unsigned int D_00206658;
extern int D_00206680;
extern Row D_00206688[];
extern unsigned short D_0020664C;
extern unsigned short D_00206650;
extern char *D_00206668;
extern char *D_0020666C;
extern char D_0032D0C0[];
extern char D_0032D0F8[];

extern void func_0A6280(void *p);
extern void func_0A8E80(int mode, float *offsets);
extern void func_0CA018(int a);
extern void func_0AE938(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_0A8CA0(unsigned int a);
extern void func_0AB500(void *p);
extern int func_0AE708(int a, unsigned short *r, float f);
extern int func_0A8680(unsigned short *r);
extern void func_0AAA48(short x, short y, char *text, float sx, float sy);
extern void func_0A9B58(short x, short y, char *text, float sx, float sy);
extern void func_0AB0F8(short x, short y, char *text, float sx, float sy);

void func_0D6A78(void)
{
    union Bounds { unsigned int edge[4]; unsigned short half[8]; } left, right;
    char text[512];
    float scale;
    unsigned int available;

    if (D_00206674 != 0) return;
    func_0A6280(D_0032D0C0);
    func_0A8E80(2, 0);
    if (D_00206654 == 0) return;
    func_0CA018(0x10);
    func_0AE938(D_00206688[D_00206680].panel, 0xEF, 0x87, D_00206688[D_00206680].caption, 0xFFFFFFFF, 0.0f);
    func_0A8CA0(0xFFFFFFFF);
    func_0AB500(D_0032D0F8);
    if (D_00206660 != 0) return;
    switch (D_00206658) {
    case 2:
        func_0AE708(D_00206688[D_00206680].singleSlot, left.half, 0.0f);
        func_0AAA48(func_0A8680(left.half), left.half[6] + D_00206650, D_0020666C, 0.9f, 0.9f);
        break;
    case 1:
        func_0AE708(D_00206688[D_00206680].singleSlot, left.half, 0.0f);
        func_0AAA48(func_0A8680(left.half), left.half[6] + D_00206650, D_00206668, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        scale = 0.9f;
        func_0AE708(D_00206688[D_00206680].leftSlot, left.half, 0.0f);
        func_0AE708(D_00206688[D_00206680].rightSlot, right.half, 0.0f);
        available = right.edge[2] - left.edge[0] - 4;
        sprintf(text, D_PAL_L01_00215E10, D_00206668, D_0020666C);
        if (available < func_0A9878(text))
            scale = 0.7f;
        func_0A9B58(left.half[0] + D_0020664C, left.half[6] + D_00206650, D_00206668, scale, scale);
        func_0AE708(D_00206688[D_00206680].rightSlot, left.half, 0.0f);
        func_0AB0F8(right.half[4] + D_0020664C, right.half[6] + D_00206650, D_0020666C, scale, scale);
        break;
    }
}
