/* RAC5 role
 * Symbol: func_0D3D28
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the active message panel unless it is hidden. It draws the
 *   panel background, then the caption of the current layout in white, and
 *   when no choice has been made it adds one or two button captions: a single
 *   centred one for button sets 1 and 2, a left and a right one for sets 3 to
 *   6. Positions come from the layout slots plus a common offset.
 * Evidence: The layout rows in D_001F0488 give the slot numbers passed to
 *   func_0AB9B8, func_0A5930 returns the centre of a slot rectangle and
 *   func_0A7CF8, func_0A6E08 and func_0A83A8 draw text at a position with two
 *   scales. D_001F0458 selects the button set. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0D3D28; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0D3D28 */
typedef struct Row {
    int panel;
    int caption;
    int unused_08;
    int leftSlot;
    int singleSlot;
    int rightSlot;
} Row;

extern int D_001F0474;
extern int D_001F0454;
extern int D_001F0460;
extern unsigned int D_001F0458;
extern int D_001F0480;
extern Row D_001F0488[];
extern unsigned short D_001F044C;
extern unsigned short D_001F0450;
extern char *D_001F0468;
extern char *D_001F046C;
extern char D_00314840[];
extern char D_00314878[];

extern void func_0A3530(void *p);
extern void func_0A6130(int mode, float *offsets);
extern void func_0C72C8(int a);
extern void func_0ABBE8(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_0A5F50(unsigned int a);
extern void func_0A87B0(void *p);
extern int func_0AB9B8(int a, unsigned short *r, float f);
extern int func_0A5930(unsigned short *r);
extern void func_0A7CF8(short x, short y, char *text, float sx, float sy);
extern void func_0A6E08(short x, short y, char *text, float sx, float sy);
extern void func_0A83A8(short x, short y, char *text, float sx, float sy);

void func_0D3D28(void)
{
    unsigned short r[8];

    if (D_001F0474 != 0) return;
    func_0A3530(D_00314840);
    func_0A6130(2, 0);
    if (D_001F0454 == 0) return;
    func_0C72C8(0x14);
    func_0ABBE8(D_001F0488[D_001F0480].panel, 0xEF, 0x87, D_001F0488[D_001F0480].caption, 0xFFFFFFFF, 0.0f);
    func_0A5F50(0xFFFFFFFF);
    func_0A87B0(D_00314878);
    if (D_001F0460 != 0) return;
    switch (D_001F0458) {
    case 2:
        func_0AB9B8(D_001F0488[D_001F0480].singleSlot, r, 0.0f);
        func_0A7CF8(func_0A5930(r), r[6] + D_001F0450, D_001F046C, 0.9f, 0.9f);
        break;
    case 1:
        func_0AB9B8(D_001F0488[D_001F0480].singleSlot, r, 0.0f);
        func_0A7CF8(func_0A5930(r), r[6] + D_001F0450, D_001F0468, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        func_0AB9B8(D_001F0488[D_001F0480].leftSlot, r, 0.0f);
        func_0A6E08(r[0] + D_001F044C, r[6] + D_001F0450, D_001F0468, 0.9f, 0.9f);
        func_0AB9B8(D_001F0488[D_001F0480].rightSlot, r, 0.0f);
        func_0A83A8(r[4] + D_001F044C, r[6] + D_001F0450, D_001F046C, 0.9f, 0.9f);
        break;
    }
}
