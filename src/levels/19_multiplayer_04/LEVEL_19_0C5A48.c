/* RAC5 role
 * Symbol: func_0C5A48
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the active message panel unless it is hidden. It draws the
 *   panel background, then the caption of the current layout in white, and
 *   when no choice has been made it adds one or two button captions: a single
 *   centred one for button sets 1 and 2, a left and a right one for sets 3 to
 *   6. Positions come from the layout slots plus a common offset.
 * Evidence: The layout rows in D_001B56B8 give the slot numbers passed to
 *   func_09C688, func_0965A0 returns the centre of a slot rectangle and
 *   func_0989C8, func_097AD8 and func_099078 draw text at a position with two
 *   scales. D_001B5688 selects the button set. The original name is not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0C5A48; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0C5A48 */
typedef struct Row {
    int panel;
    int caption;
    int unused_08;
    int leftSlot;
    int singleSlot;
    int rightSlot;
} Row;

extern int D_001B56A4;
extern int D_001B5684;
extern int D_001B5690;
extern unsigned int D_001B5688;
extern int D_001B56B0;
extern Row D_001B56B8[];
extern unsigned short D_001B567C;
extern unsigned short D_001B5680;
extern char *D_001B5698;
extern char *D_001B569C;
extern char D_0027B2C0[];
extern char D_0027B2F8[];

extern void func_094CA8(void *p);
extern void func_096DD0(int mode, float *offsets);
extern void func_0B8CB8(int a);
extern void func_09C8B8(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_096BF0(unsigned int a);
extern void func_099480(void *p);
extern int func_09C688(int a, unsigned short *r, float f);
extern int func_0965A0(unsigned short *r);
extern void func_0989C8(short x, short y, char *text, float sx, float sy);
extern void func_097AD8(short x, short y, char *text, float sx, float sy);
extern void func_099078(short x, short y, char *text, float sx, float sy);

void func_0C5A48(void)
{
    unsigned short r[8];

    if (D_001B56A4 != 0) return;
    func_094CA8(D_0027B2C0);
    func_096DD0(2, 0);
    if (D_001B5684 == 0) return;
    func_0B8CB8(0x14);
    func_09C8B8(D_001B56B8[D_001B56B0].panel, 0xEF, 0x87, D_001B56B8[D_001B56B0].caption, 0xFFFFFFFF, 0.0f);
    func_096BF0(0xFFFFFFFF);
    func_099480(D_0027B2F8);
    if (D_001B5690 != 0) return;
    switch (D_001B5688) {
    case 2:
        func_09C688(D_001B56B8[D_001B56B0].singleSlot, r, 0.0f);
        func_0989C8(func_0965A0(r), r[6] + D_001B5680, D_001B569C, 0.9f, 0.9f);
        break;
    case 1:
        func_09C688(D_001B56B8[D_001B56B0].singleSlot, r, 0.0f);
        func_0989C8(func_0965A0(r), r[6] + D_001B5680, D_001B5698, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        func_09C688(D_001B56B8[D_001B56B0].leftSlot, r, 0.0f);
        func_097AD8(r[0] + D_001B567C, r[6] + D_001B5680, D_001B5698, 0.9f, 0.9f);
        func_09C688(D_001B56B8[D_001B56B0].rightSlot, r, 0.0f);
        func_099078(r[4] + D_001B567C, r[6] + D_001B5680, D_001B569C, 0.9f, 0.9f);
        break;
    }
}
