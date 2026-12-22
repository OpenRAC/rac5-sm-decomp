/* RAC5 role
 * Symbol: func_0E1A38
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the active message panel unless it is hidden. It draws the
 *   panel background, then the caption of the current layout in white, and
 *   when no choice has been made it adds one or two button captions: a single
 *   centred one for button sets 1 and 2, a left and a right one for sets 3 to
 *   6. Positions come from the layout slots plus a common offset.
 * Evidence: The layout rows in D_0024F548 give the slot numbers passed to
 *   func_0B9040, func_0B2F78 returns the centre of a slot rectangle and
 *   func_0B5380, func_0B4490 and func_0B5A30 draw text at a position with two
 *   scales. D_0024F518 selects the button set. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0E1A38; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0E1A38 */
typedef struct Row {
    int panel;
    int caption;
    int unused_08;
    int leftSlot;
    int singleSlot;
    int rightSlot;
} Row;

extern int D_0024F534;
extern int D_0024F514;
extern int D_0024F520;
extern unsigned int D_0024F518;
extern int D_0024F540;
extern Row D_0024F548[];
extern unsigned short D_0024F50C;
extern unsigned short D_0024F510;
extern char *D_0024F528;
extern char *D_0024F52C;
extern char D_0037C340[];
extern char D_0037C378[];

extern void func_0B0B78(void *p);
extern void func_0B37B8(int mode, float *offsets);
extern void func_0D4F40(int a);
extern void func_0B9270(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_0B35D8(unsigned int a);
extern void func_0B5E38(void *p);
extern int func_0B9040(int a, unsigned short *r, float f);
extern int func_0B2F78(unsigned short *r);
extern void func_0B5380(short x, short y, char *text, float sx, float sy);
extern void func_0B4490(short x, short y, char *text, float sx, float sy);
extern void func_0B5A30(short x, short y, char *text, float sx, float sy);

void func_0E1A38(void)
{
    unsigned short r[8];

    if (D_0024F534 != 0) return;
    func_0B0B78(D_0037C340);
    func_0B37B8(2, 0);
    if (D_0024F514 == 0) return;
    func_0D4F40(0x14);
    func_0B9270(D_0024F548[D_0024F540].panel, 0xEF, 0x87, D_0024F548[D_0024F540].caption, 0xFFFFFFFF, 0.0f);
    func_0B35D8(0xFFFFFFFF);
    func_0B5E38(D_0037C378);
    if (D_0024F520 != 0) return;
    switch (D_0024F518) {
    case 2:
        func_0B9040(D_0024F548[D_0024F540].singleSlot, r, 0.0f);
        func_0B5380(func_0B2F78(r), r[6] + D_0024F510, D_0024F52C, 0.9f, 0.9f);
        break;
    case 1:
        func_0B9040(D_0024F548[D_0024F540].singleSlot, r, 0.0f);
        func_0B5380(func_0B2F78(r), r[6] + D_0024F510, D_0024F528, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        func_0B9040(D_0024F548[D_0024F540].leftSlot, r, 0.0f);
        func_0B4490(r[0] + D_0024F50C, r[6] + D_0024F510, D_0024F528, 0.9f, 0.9f);
        func_0B9040(D_0024F548[D_0024F540].rightSlot, r, 0.0f);
        func_0B5A30(r[4] + D_0024F50C, r[6] + D_0024F510, D_0024F52C, 0.9f, 0.9f);
        break;
    }
}
