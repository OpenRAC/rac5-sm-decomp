/* RAC5 role
 * Symbol: func_0D1378
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the active message panel unless it is hidden. It draws the
 *   panel background, then the caption of the current layout in white, and
 *   when no choice has been made it adds one or two button captions: a single
 *   centred one for button sets 1 and 2, a left and a right one for sets 3 to
 *   6. Positions come from the layout slots plus a common offset.
 * Evidence: The layout rows in D_001F5588 give the slot numbers passed to
 *   func_0A8ED8, func_0A2E50 returns the centre of a slot rectangle and
 *   func_0A5218, func_0A4328 and func_0A58C8 draw text at a position with two
 *   scales. D_001F5558 selects the button set. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0D1378; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0D1378 */
typedef struct Row {
    int panel;
    int caption;
    int unused_08;
    int leftSlot;
    int singleSlot;
    int rightSlot;
} Row;

extern int D_001F5574;
extern int D_001F5554;
extern int D_001F5560;
extern unsigned int D_001F5558;
extern int D_001F5580;
extern Row D_001F5588[];
extern unsigned short D_001F554C;
extern unsigned short D_001F5550;
extern char *D_001F5568;
extern char *D_001F556C;
extern char D_00319E40[];
extern char D_00319E78[];

extern void func_0A0A50(void *p);
extern void func_0A3650(int mode, float *offsets);
extern void func_0C4918(int a);
extern void func_0A9108(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_0A3470(unsigned int a);
extern void func_0A5CD0(void *p);
extern int func_0A8ED8(int a, unsigned short *r, float f);
extern int func_0A2E50(unsigned short *r);
extern void func_0A5218(short x, short y, char *text, float sx, float sy);
extern void func_0A4328(short x, short y, char *text, float sx, float sy);
extern void func_0A58C8(short x, short y, char *text, float sx, float sy);

void func_0D1378(void)
{
    unsigned short r[8];

    if (D_001F5574 != 0) return;
    func_0A0A50(D_00319E40);
    func_0A3650(2, 0);
    if (D_001F5554 == 0) return;
    func_0C4918(0x14);
    func_0A9108(D_001F5588[D_001F5580].panel, 0xEF, 0x87, D_001F5588[D_001F5580].caption, 0xFFFFFFFF, 0.0f);
    func_0A3470(0xFFFFFFFF);
    func_0A5CD0(D_00319E78);
    if (D_001F5560 != 0) return;
    switch (D_001F5558) {
    case 2:
        func_0A8ED8(D_001F5588[D_001F5580].singleSlot, r, 0.0f);
        func_0A5218(func_0A2E50(r), r[6] + D_001F5550, D_001F556C, 0.9f, 0.9f);
        break;
    case 1:
        func_0A8ED8(D_001F5588[D_001F5580].singleSlot, r, 0.0f);
        func_0A5218(func_0A2E50(r), r[6] + D_001F5550, D_001F5568, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        func_0A8ED8(D_001F5588[D_001F5580].leftSlot, r, 0.0f);
        func_0A4328(r[0] + D_001F554C, r[6] + D_001F5550, D_001F5568, 0.9f, 0.9f);
        func_0A8ED8(D_001F5588[D_001F5580].rightSlot, r, 0.0f);
        func_0A58C8(r[4] + D_001F554C, r[6] + D_001F5550, D_001F556C, 0.9f, 0.9f);
        break;
    }
}
