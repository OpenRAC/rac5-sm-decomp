/* RAC5 role
 * Symbol: func_0D03D0
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the active message panel unless it is hidden. It draws the
 *   panel background, then the caption of the current layout in white, and
 *   when no choice has been made it adds one or two button captions: a single
 *   centred one for button sets 1 and 2, a left and a right one for sets 3 to
 *   6. Positions come from the layout slots plus a common offset.
 * Evidence: The layout rows in D_001D7308 give the slot numbers passed to
 *   func_0A7F80, func_0A1EF8 returns the centre of a slot rectangle and
 *   func_0A42C0, func_0A33D0 and func_0A4970 draw text at a position with two
 *   scales. D_001D72D8 selects the button set. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0D03D0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0D03D0 */
typedef struct Row {
    int panel;
    int caption;
    int unused_08;
    int leftSlot;
    int singleSlot;
    int rightSlot;
} Row;

extern int D_001D72F4;
extern int D_001D72D4;
extern int D_001D72E0;
extern unsigned int D_001D72D8;
extern int D_001D7300;
extern Row D_001D7308[];
extern unsigned short D_001D72CC;
extern unsigned short D_001D72D0;
extern char *D_001D72E8;
extern char *D_001D72EC;
extern char D_002F8F80[];
extern char D_002F8FB8[];

extern void func_09FAF8(void *p);
extern void func_0A26F8(int mode, float *offsets);
extern void func_0C38E0(int a);
extern void func_0A81B0(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_0A2518(unsigned int a);
extern void func_0A4D78(void *p);
extern int func_0A7F80(int a, unsigned short *r, float f);
extern int func_0A1EF8(unsigned short *r);
extern void func_0A42C0(short x, short y, char *text, float sx, float sy);
extern void func_0A33D0(short x, short y, char *text, float sx, float sy);
extern void func_0A4970(short x, short y, char *text, float sx, float sy);

void func_0D03D0(void)
{
    unsigned short r[8];

    if (D_001D72F4 != 0) return;
    func_09FAF8(D_002F8F80);
    func_0A26F8(2, 0);
    if (D_001D72D4 == 0) return;
    func_0C38E0(0x14);
    func_0A81B0(D_001D7308[D_001D7300].panel, 0xEF, 0x87, D_001D7308[D_001D7300].caption, 0xFFFFFFFF, 0.0f);
    func_0A2518(0xFFFFFFFF);
    func_0A4D78(D_002F8FB8);
    if (D_001D72E0 != 0) return;
    switch (D_001D72D8) {
    case 2:
        func_0A7F80(D_001D7308[D_001D7300].singleSlot, r, 0.0f);
        func_0A42C0(func_0A1EF8(r), r[6] + D_001D72D0, D_001D72EC, 0.9f, 0.9f);
        break;
    case 1:
        func_0A7F80(D_001D7308[D_001D7300].singleSlot, r, 0.0f);
        func_0A42C0(func_0A1EF8(r), r[6] + D_001D72D0, D_001D72E8, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        func_0A7F80(D_001D7308[D_001D7300].leftSlot, r, 0.0f);
        func_0A33D0(r[0] + D_001D72CC, r[6] + D_001D72D0, D_001D72E8, 0.9f, 0.9f);
        func_0A7F80(D_001D7308[D_001D7300].rightSlot, r, 0.0f);
        func_0A4970(r[4] + D_001D72CC, r[6] + D_001D72D0, D_001D72EC, 0.9f, 0.9f);
        break;
    }
}
