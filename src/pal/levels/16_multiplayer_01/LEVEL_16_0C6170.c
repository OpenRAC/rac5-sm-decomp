/* RAC5 role
 * Symbol: func_0C6170
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the panel and its captions, shrinking paired labels
 *   when space is limited.
 * Evidence: The combined width is compared with the slot span minus
 *   four. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0C6F48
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
extern unsigned int func_097F68(char *text);
extern const char D_PAL_L16_001CABD0[];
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
    union Bounds { unsigned int edge[4]; unsigned short half[8]; } left, right;
    char text[512];
    float scale;
    unsigned int available;

    if (D_001B4524 != 0) return;
    func_095418(D_0027B140);
    func_097540(2, 0);
    if (D_001B4504 == 0) return;
    func_0B93E0(0x10);
    func_09D028(D_001B4538[D_001B4530].panel, 0xEF, 0x87, D_001B4538[D_001B4530].caption, 0xFFFFFFFF, 0.0f);
    func_097360(0xFFFFFFFF);
    func_099BF0(D_0027B178);
    if (D_001B4510 != 0) return;
    switch (D_001B4508) {
    case 2:
        func_09CDF8(D_001B4538[D_001B4530].singleSlot, left.half, 0.0f);
        func_099138(func_096D10(left.half), left.half[6] + D_001B4500, D_001B451C, 0.9f, 0.9f);
        break;
    case 1:
        func_09CDF8(D_001B4538[D_001B4530].singleSlot, left.half, 0.0f);
        func_099138(func_096D10(left.half), left.half[6] + D_001B4500, D_001B4518, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        scale = 0.9f;
        func_09CDF8(D_001B4538[D_001B4530].leftSlot, left.half, 0.0f);
        func_09CDF8(D_001B4538[D_001B4530].rightSlot, right.half, 0.0f);
        available = right.edge[2] - left.edge[0] - 4;
        sprintf(text, D_PAL_L16_001CABD0, D_001B4518, D_001B451C);
        if (available < func_097F68(text))
            scale = 0.7f;
        func_098248(left.half[0] + D_001B44FC, left.half[6] + D_001B4500, D_001B4518, scale, scale);
        func_09CDF8(D_001B4538[D_001B4530].rightSlot, left.half, 0.0f);
        func_0997E8(right.half[4] + D_001B44FC, right.half[6] + D_001B4500, D_001B451C, scale, scale);
        break;
    }
}
