/* RAC5 role
 * Symbol: func_0C56B0
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the panel and its captions, shrinking paired labels
 *   when space is limited.
 * Evidence: The combined width is compared with the slot span minus
 *   four. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0C6488
 */
typedef struct Row {
    int panel;
    int caption;
    int unused_08;
    int leftSlot;
    int singleSlot;
    int rightSlot;
} Row;

extern int sprintf(char *, const char *, ...);
extern unsigned int func_097460(char *text);
extern const char D_PAL_L17_001BE150[];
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
    union Bounds { unsigned int edge[4]; unsigned short half[8]; } left, right;
    char text[512];
    float scale;
    unsigned int available;

    if (D_001A7B24 != 0) return;
    func_094910(D_0026C440);
    func_096A38(2, 0);
    if (D_001A7B04 == 0) return;
    func_0B8920(0x10);
    func_09C520(D_001A7B38[D_001A7B30].panel, 0xEF, 0x87, D_001A7B38[D_001A7B30].caption, 0xFFFFFFFF, 0.0f);
    func_096858(0xFFFFFFFF);
    func_0990E8(D_0026C478);
    if (D_001A7B10 != 0) return;
    switch (D_001A7B08) {
    case 2:
        func_09C2F0(D_001A7B38[D_001A7B30].singleSlot, left.half, 0.0f);
        func_098630(func_096208(left.half), left.half[6] + D_001A7B00, D_001A7B1C, 0.9f, 0.9f);
        break;
    case 1:
        func_09C2F0(D_001A7B38[D_001A7B30].singleSlot, left.half, 0.0f);
        func_098630(func_096208(left.half), left.half[6] + D_001A7B00, D_001A7B18, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        scale = 0.9f;
        func_09C2F0(D_001A7B38[D_001A7B30].leftSlot, left.half, 0.0f);
        func_09C2F0(D_001A7B38[D_001A7B30].rightSlot, right.half, 0.0f);
        available = right.edge[2] - left.edge[0] - 4;
        sprintf(text, D_PAL_L17_001BE150, D_001A7B18, D_001A7B1C);
        if (available < func_097460(text))
            scale = 0.7f;
        func_097740(left.half[0] + D_001A7AFC, left.half[6] + D_001A7B00, D_001A7B18, scale, scale);
        func_09C2F0(D_001A7B38[D_001A7B30].rightSlot, left.half, 0.0f);
        func_098CE0(right.half[4] + D_001A7AFC, right.half[6] + D_001A7B00, D_001A7B1C, scale, scale);
        break;
    }
}
