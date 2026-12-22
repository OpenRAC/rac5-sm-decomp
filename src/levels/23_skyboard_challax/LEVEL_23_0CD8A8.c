/* RAC5 role
 * Symbol: func_0CD8A8
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the active message panel unless it is hidden. It draws the
 *   panel background, then the caption of the current layout in white, and
 *   when no choice has been made it adds one or two button captions: a single
 *   centred one for button sets 1 and 2, a left and a right one for sets 3 to
 *   6. Positions come from the layout slots plus a common offset.
 * Evidence: The layout rows in D_001D9A88 give the slot numbers passed to
 *   func_0A5478, func_09F3F0 returns the centre of a slot rectangle and
 *   func_0A17B8, func_0A08C8 and func_0A1E68 draw text at a position with two
 *   scales. D_001D9A58 selects the button set. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0CD8A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0CD8A8 */
typedef struct Row {
    int panel;
    int caption;
    int unused_08;
    int leftSlot;
    int singleSlot;
    int rightSlot;
} Row;

extern int D_001D9A74;
extern int D_001D9A54;
extern int D_001D9A60;
extern unsigned int D_001D9A58;
extern int D_001D9A80;
extern Row D_001D9A88[];
extern unsigned short D_001D9A4C;
extern unsigned short D_001D9A50;
extern char *D_001D9A68;
extern char *D_001D9A6C;
extern char D_002FE500[];
extern char D_002FE538[];

extern void func_09CFF0(void *p);
extern void func_09FBF0(int mode, float *offsets);
extern void func_0C0E50(int a);
extern void func_0A56A8(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_09FA10(unsigned int a);
extern void func_0A2270(void *p);
extern int func_0A5478(int a, unsigned short *r, float f);
extern int func_09F3F0(unsigned short *r);
extern void func_0A17B8(short x, short y, char *text, float sx, float sy);
extern void func_0A08C8(short x, short y, char *text, float sx, float sy);
extern void func_0A1E68(short x, short y, char *text, float sx, float sy);

void func_0CD8A8(void)
{
    unsigned short r[8];

    if (D_001D9A74 != 0) return;
    func_09CFF0(D_002FE500);
    func_09FBF0(2, 0);
    if (D_001D9A54 == 0) return;
    func_0C0E50(0x14);
    func_0A56A8(D_001D9A88[D_001D9A80].panel, 0xEF, 0x87, D_001D9A88[D_001D9A80].caption, 0xFFFFFFFF, 0.0f);
    func_09FA10(0xFFFFFFFF);
    func_0A2270(D_002FE538);
    if (D_001D9A60 != 0) return;
    switch (D_001D9A58) {
    case 2:
        func_0A5478(D_001D9A88[D_001D9A80].singleSlot, r, 0.0f);
        func_0A17B8(func_09F3F0(r), r[6] + D_001D9A50, D_001D9A6C, 0.9f, 0.9f);
        break;
    case 1:
        func_0A5478(D_001D9A88[D_001D9A80].singleSlot, r, 0.0f);
        func_0A17B8(func_09F3F0(r), r[6] + D_001D9A50, D_001D9A68, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        func_0A5478(D_001D9A88[D_001D9A80].leftSlot, r, 0.0f);
        func_0A08C8(r[0] + D_001D9A4C, r[6] + D_001D9A50, D_001D9A68, 0.9f, 0.9f);
        func_0A5478(D_001D9A88[D_001D9A80].rightSlot, r, 0.0f);
        func_0A1E68(r[4] + D_001D9A4C, r[6] + D_001D9A50, D_001D9A6C, 0.9f, 0.9f);
        break;
    }
}
