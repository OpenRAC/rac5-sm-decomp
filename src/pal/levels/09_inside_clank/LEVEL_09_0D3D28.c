/* RAC5 role
 * Symbol: func_0D3D28
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the panel and its captions, shrinking paired labels
 *   when space is limited.
 * Evidence: The combined width is compared with the slot span minus
 *   four. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0D4B90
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
extern unsigned int func_0A6B28(char *text);
extern const char D_PAL_L09_001FFB10[];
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
    union Bounds { unsigned int edge[4]; unsigned short half[8]; } left, right;
    char text[512];
    float scale;
    unsigned int available;

    if (D_001F0474 != 0) return;
    func_0A3530(D_00314840);
    func_0A6130(2, 0);
    if (D_001F0454 == 0) return;
    func_0C72C8(0x10);
    func_0ABBE8(D_001F0488[D_001F0480].panel, 0xEF, 0x87, D_001F0488[D_001F0480].caption, 0xFFFFFFFF, 0.0f);
    func_0A5F50(0xFFFFFFFF);
    func_0A87B0(D_00314878);
    if (D_001F0460 != 0) return;
    switch (D_001F0458) {
    case 2:
        func_0AB9B8(D_001F0488[D_001F0480].singleSlot, left.half, 0.0f);
        func_0A7CF8(func_0A5930(left.half), left.half[6] + D_001F0450, D_001F046C, 0.9f, 0.9f);
        break;
    case 1:
        func_0AB9B8(D_001F0488[D_001F0480].singleSlot, left.half, 0.0f);
        func_0A7CF8(func_0A5930(left.half), left.half[6] + D_001F0450, D_001F0468, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        scale = 0.9f;
        func_0AB9B8(D_001F0488[D_001F0480].leftSlot, left.half, 0.0f);
        func_0AB9B8(D_001F0488[D_001F0480].rightSlot, right.half, 0.0f);
        available = right.edge[2] - left.edge[0] - 4;
        sprintf(text, D_PAL_L09_001FFB10, D_001F0468, D_001F046C);
        if (available < func_0A6B28(text))
            scale = 0.7f;
        func_0A6E08(left.half[0] + D_001F044C, left.half[6] + D_001F0450, D_001F0468, scale, scale);
        func_0AB9B8(D_001F0488[D_001F0480].rightSlot, left.half, 0.0f);
        func_0A83A8(right.half[4] + D_001F044C, right.half[6] + D_001F0450, D_001F046C, scale, scale);
        break;
    }
}
