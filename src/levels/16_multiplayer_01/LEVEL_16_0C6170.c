/* RAC5 role
 * Symbol: func_0C6170
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the active message panel unless it is hidden. It draws the
 *   panel background, then the caption of the current layout in white, and
 *   when no choice has been made it adds one or two button captions: a single
 *   centred one for button sets 1 and 2, a left and a right one for sets 3 to
 *   6. Positions come from the layout slots plus a common offset.
 * Evidence: The layout rows in D_001B4538 give the slot numbers passed to
 *   func_09CDF8, func_096D10 returns the centre of a slot rectangle and
 *   func_099138, func_098248 and func_0997E8 draw text at a position with two
 *   scales. D_001B4508 selects the button set. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0C6170; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0C6170 */
typedef struct Row {
    int panel;
    int caption;
    int unused_08;
    int leftSlot;
    int singleSlot;
    int rightSlot;
} Row;

extern int D_001B4524;
extern int D_001B4504;
extern int D_001B4510;
extern unsigned int D_001B4508;
extern int D_001B4530;
extern Row D_001B4538[];
extern unsigned short D_001B44FC;
extern unsigned short D_001B4500;
extern char *D_001B4518;
extern char *D_001B451C;
extern char D_0027B140[];
extern char D_0027B178[];

extern void func_095418(void *p);
extern void func_097540(int mode, float *offsets);
extern void func_0B93E0(int a);
extern void func_09D028(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_097360(unsigned int a);
extern void func_099BF0(void *p);
extern int func_09CDF8(int a, unsigned short *r, float f);
extern int func_096D10(unsigned short *r);
extern void func_099138(short x, short y, char *text, float sx, float sy);
extern void func_098248(short x, short y, char *text, float sx, float sy);
extern void func_0997E8(short x, short y, char *text, float sx, float sy);

void func_0C6170(void)
{
    unsigned short r[8];

    if (D_001B4524 != 0) return;
    func_095418(D_0027B140);
    func_097540(2, 0);
    if (D_001B4504 == 0) return;
    func_0B93E0(0x14);
    func_09D028(D_001B4538[D_001B4530].panel, 0xEF, 0x87, D_001B4538[D_001B4530].caption, 0xFFFFFFFF, 0.0f);
    func_097360(0xFFFFFFFF);
    func_099BF0(D_0027B178);
    if (D_001B4510 != 0) return;
    switch (D_001B4508) {
    case 2:
        func_09CDF8(D_001B4538[D_001B4530].singleSlot, r, 0.0f);
        func_099138(func_096D10(r), r[6] + D_001B4500, D_001B451C, 0.9f, 0.9f);
        break;
    case 1:
        func_09CDF8(D_001B4538[D_001B4530].singleSlot, r, 0.0f);
        func_099138(func_096D10(r), r[6] + D_001B4500, D_001B4518, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        func_09CDF8(D_001B4538[D_001B4530].leftSlot, r, 0.0f);
        func_098248(r[0] + D_001B44FC, r[6] + D_001B4500, D_001B4518, 0.9f, 0.9f);
        func_09CDF8(D_001B4538[D_001B4530].rightSlot, r, 0.0f);
        func_0997E8(r[4] + D_001B44FC, r[6] + D_001B4500, D_001B451C, 0.9f, 0.9f);
        break;
    }
}
