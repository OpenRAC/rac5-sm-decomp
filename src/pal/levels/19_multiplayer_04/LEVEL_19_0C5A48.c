/* RAC5 role
 * Symbol: func_0C5A48
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the panel and its captions, shrinking paired labels
 *   when space is limited.
 * Evidence: The combined width is compared with the slot span minus
 *   four. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0C6820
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
extern unsigned int func_0977F8(char *text);
extern const char D_PAL_L19_001CBED0[];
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
    union Bounds { unsigned int edge[4]; unsigned short half[8]; } left, right;
    char text[512];
    float scale;
    unsigned int available;

    if (D_001B56A4 != 0) return;
    func_094CA8(D_0027B2C0);
    func_096DD0(2, 0);
    if (D_001B5684 == 0) return;
    func_0B8CB8(0x10);
    func_09C8B8(D_001B56B8[D_001B56B0].panel, 0xEF, 0x87, D_001B56B8[D_001B56B0].caption, 0xFFFFFFFF, 0.0f);
    func_096BF0(0xFFFFFFFF);
    func_099480(D_0027B2F8);
    if (D_001B5690 != 0) return;
    switch (D_001B5688) {
    case 2:
        func_09C688(D_001B56B8[D_001B56B0].singleSlot, left.half, 0.0f);
        func_0989C8(func_0965A0(left.half), left.half[6] + D_001B5680, D_001B569C, 0.9f, 0.9f);
        break;
    case 1:
        func_09C688(D_001B56B8[D_001B56B0].singleSlot, left.half, 0.0f);
        func_0989C8(func_0965A0(left.half), left.half[6] + D_001B5680, D_001B5698, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        scale = 0.9f;
        func_09C688(D_001B56B8[D_001B56B0].leftSlot, left.half, 0.0f);
        func_09C688(D_001B56B8[D_001B56B0].rightSlot, right.half, 0.0f);
        available = right.edge[2] - left.edge[0] - 4;
        sprintf(text, D_PAL_L19_001CBED0, D_001B5698, D_001B569C);
        if (available < func_0977F8(text))
            scale = 0.7f;
        func_097AD8(left.half[0] + D_001B567C, left.half[6] + D_001B5680, D_001B5698, scale, scale);
        func_09C688(D_001B56B8[D_001B56B0].rightSlot, left.half, 0.0f);
        func_099078(right.half[4] + D_001B567C, right.half[6] + D_001B5680, D_001B569C, scale, scale);
        break;
    }
}
