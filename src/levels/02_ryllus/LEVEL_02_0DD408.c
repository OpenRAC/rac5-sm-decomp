/* RAC5 role
 * Symbol: func_0DD408
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the active message panel unless it is hidden. It draws the
 *   panel background, then the caption of the current layout in white, and
 *   when no choice has been made it adds one or two button captions: a single
 *   centred one for button sets 1 and 2, a left and a right one for sets 3 to
 *   6. Positions come from the layout slots plus a common offset.
 * Evidence: The layout rows in D_0021B648 give the slot numbers passed to
 *   func_0B5018, func_0AEF90 returns the centre of a slot rectangle and
 *   func_0B1358, func_0B0468 and func_0B1A08 draw text at a position with two
 *   scales. D_0021B618 selects the button set. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0DD408; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0DD408 */
typedef struct Row {
    int panel;
    int caption;
    int unused_08;
    int leftSlot;
    int singleSlot;
    int rightSlot;
} Row;

extern int D_0021B634;
extern int D_0021B614;
extern int D_0021B620;
extern unsigned int D_0021B618;
extern int D_0021B640;
extern Row D_0021B648[];
extern unsigned short D_0021B60C;
extern unsigned short D_0021B610;
extern char *D_0021B628;
extern char *D_0021B62C;
extern char D_003445C0[];
extern char D_003445F8[];

extern void func_0ACB90(void *p);
extern void func_0AF790(int mode, float *offsets);
extern void func_0D0928(int a);
extern void func_0B5248(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_0AF5B0(unsigned int a);
extern void func_0B1E10(void *p);
extern int func_0B5018(int a, unsigned short *r, float f);
extern int func_0AEF90(unsigned short *r);
extern void func_0B1358(short x, short y, char *text, float sx, float sy);
extern void func_0B0468(short x, short y, char *text, float sx, float sy);
extern void func_0B1A08(short x, short y, char *text, float sx, float sy);

void func_0DD408(void)
{
    unsigned short r[8];

    if (D_0021B634 != 0) return;
    func_0ACB90(D_003445C0);
    func_0AF790(2, 0);
    if (D_0021B614 == 0) return;
    func_0D0928(0x14);
    func_0B5248(D_0021B648[D_0021B640].panel, 0xEF, 0x87, D_0021B648[D_0021B640].caption, 0xFFFFFFFF, 0.0f);
    func_0AF5B0(0xFFFFFFFF);
    func_0B1E10(D_003445F8);
    if (D_0021B620 != 0) return;
    switch (D_0021B618) {
    case 2:
        func_0B5018(D_0021B648[D_0021B640].singleSlot, r, 0.0f);
        func_0B1358(func_0AEF90(r), r[6] + D_0021B610, D_0021B62C, 0.9f, 0.9f);
        break;
    case 1:
        func_0B5018(D_0021B648[D_0021B640].singleSlot, r, 0.0f);
        func_0B1358(func_0AEF90(r), r[6] + D_0021B610, D_0021B628, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        func_0B5018(D_0021B648[D_0021B640].leftSlot, r, 0.0f);
        func_0B0468(r[0] + D_0021B60C, r[6] + D_0021B610, D_0021B628, 0.9f, 0.9f);
        func_0B5018(D_0021B648[D_0021B640].rightSlot, r, 0.0f);
        func_0B1A08(r[4] + D_0021B60C, r[6] + D_0021B610, D_0021B62C, 0.9f, 0.9f);
        break;
    }
}
