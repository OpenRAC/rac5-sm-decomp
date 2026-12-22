/* RAC5 role
 * Symbol: func_0C56B0
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the active message panel unless it is hidden. It draws the
 *   panel background, then the caption of the current layout in white, and
 *   when no choice has been made it adds one or two button captions: a single
 *   centred one for button sets 1 and 2, a left and a right one for sets 3 to
 *   6. Positions come from the layout slots plus a common offset.
 * Evidence: The layout rows in D_001A7B38 give the slot numbers passed to
 *   func_09C2F0, func_096208 returns the centre of a slot rectangle and
 *   func_098630, func_097740 and func_098CE0 draw text at a position with two
 *   scales. D_001A7B08 selects the button set. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0C56B0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0C56B0 */
typedef struct Row {
    int panel;
    int caption;
    int unused_08;
    int leftSlot;
    int singleSlot;
    int rightSlot;
} Row;

extern int D_001A7B24;
extern int D_001A7B04;
extern int D_001A7B10;
extern unsigned int D_001A7B08;
extern int D_001A7B30;
extern Row D_001A7B38[];
extern unsigned short D_001A7AFC;
extern unsigned short D_001A7B00;
extern char *D_001A7B18;
extern char *D_001A7B1C;
extern char D_0026C440[];
extern char D_0026C478[];

extern void func_094910(void *p);
extern void func_096A38(int mode, float *offsets);
extern void func_0B8920(int a);
extern void func_09C520(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_096858(unsigned int a);
extern void func_0990E8(void *p);
extern int func_09C2F0(int a, unsigned short *r, float f);
extern int func_096208(unsigned short *r);
extern void func_098630(short x, short y, char *text, float sx, float sy);
extern void func_097740(short x, short y, char *text, float sx, float sy);
extern void func_098CE0(short x, short y, char *text, float sx, float sy);

void func_0C56B0(void)
{
    unsigned short r[8];

    if (D_001A7B24 != 0) return;
    func_094910(D_0026C440);
    func_096A38(2, 0);
    if (D_001A7B04 == 0) return;
    func_0B8920(0x14);
    func_09C520(D_001A7B38[D_001A7B30].panel, 0xEF, 0x87, D_001A7B38[D_001A7B30].caption, 0xFFFFFFFF, 0.0f);
    func_096858(0xFFFFFFFF);
    func_0990E8(D_0026C478);
    if (D_001A7B10 != 0) return;
    switch (D_001A7B08) {
    case 2:
        func_09C2F0(D_001A7B38[D_001A7B30].singleSlot, r, 0.0f);
        func_098630(func_096208(r), r[6] + D_001A7B00, D_001A7B1C, 0.9f, 0.9f);
        break;
    case 1:
        func_09C2F0(D_001A7B38[D_001A7B30].singleSlot, r, 0.0f);
        func_098630(func_096208(r), r[6] + D_001A7B00, D_001A7B18, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        func_09C2F0(D_001A7B38[D_001A7B30].leftSlot, r, 0.0f);
        func_097740(r[0] + D_001A7AFC, r[6] + D_001A7B00, D_001A7B18, 0.9f, 0.9f);
        func_09C2F0(D_001A7B38[D_001A7B30].rightSlot, r, 0.0f);
        func_098CE0(r[4] + D_001A7AFC, r[6] + D_001A7B00, D_001A7B1C, 0.9f, 0.9f);
        break;
    }
}
