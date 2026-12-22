/* RAC5 role
 * Symbol: func_0C4FB8
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the active message panel unless it is hidden. It draws the
 *   panel background, then the caption of the current layout in white, and
 *   when no choice has been made it adds one or two button captions: a single
 *   centred one for button sets 1 and 2, a left and a right one for sets 3 to
 *   6. Positions come from the layout slots plus a common offset.
 * Evidence: The layout rows in D_00165A08 give the slot numbers passed to
 *   func_09CD18, func_096C90 returns the centre of a slot rectangle and
 *   func_099058, func_098168 and func_099708 draw text at a position with two
 *   scales. D_001659D8 selects the button set. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0C4FB8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0C4FB8 */
typedef struct Row {
    int panel;
    int caption;
    int unused_08;
    int leftSlot;
    int singleSlot;
    int rightSlot;
} Row;

extern int D_001659F4;
extern int D_001659D4;
extern int D_001659E0;
extern unsigned int D_001659D8;
extern int D_00165A00;
extern Row D_00165A08[];
extern unsigned short D_001659CC;
extern unsigned short D_001659D0;
extern char *D_001659E8;
extern char *D_001659EC;
extern char D_00282C80[];
extern char D_00282CB8[];

extern void func_094890(void *p);
extern void func_097490(int mode, float *offsets);
extern void func_0B8560(int a);
extern void func_09CF48(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_0972B0(unsigned int a);
extern void func_099B10(void *p);
extern int func_09CD18(int a, unsigned short *r, float f);
extern int func_096C90(unsigned short *r);
extern void func_099058(short x, short y, char *text, float sx, float sy);
extern void func_098168(short x, short y, char *text, float sx, float sy);
extern void func_099708(short x, short y, char *text, float sx, float sy);

void func_0C4FB8(void)
{
    unsigned short r[8];

    if (D_001659F4 != 0) return;
    func_094890(D_00282C80);
    func_097490(2, 0);
    if (D_001659D4 == 0) return;
    func_0B8560(0x14);
    func_09CF48(D_00165A08[D_00165A00].panel, 0xEF, 0x87, D_00165A08[D_00165A00].caption, 0xFFFFFFFF, 0.0f);
    func_0972B0(0xFFFFFFFF);
    func_099B10(D_00282CB8);
    if (D_001659E0 != 0) return;
    switch (D_001659D8) {
    case 2:
        func_09CD18(D_00165A08[D_00165A00].singleSlot, r, 0.0f);
        func_099058(func_096C90(r), r[6] + D_001659D0, D_001659EC, 0.9f, 0.9f);
        break;
    case 1:
        func_09CD18(D_00165A08[D_00165A00].singleSlot, r, 0.0f);
        func_099058(func_096C90(r), r[6] + D_001659D0, D_001659E8, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        func_09CD18(D_00165A08[D_00165A00].leftSlot, r, 0.0f);
        func_098168(r[0] + D_001659CC, r[6] + D_001659D0, D_001659E8, 0.9f, 0.9f);
        func_09CD18(D_00165A08[D_00165A00].rightSlot, r, 0.0f);
        func_099708(r[4] + D_001659CC, r[6] + D_001659D0, D_001659EC, 0.9f, 0.9f);
        break;
    }
}
