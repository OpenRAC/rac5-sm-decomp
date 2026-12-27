/* RAC5 role
 * Symbol: func_0C5148
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the panel and its captions, shrinking paired labels
 *   when space is limited.
 * Evidence: The combined width is compared with the slot span minus
 *   four. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0C5F20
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
extern unsigned int func_096F78(char *text);
extern const char D_PAL_L18_001CC1D0[];
extern int D_001B59A4;
extern int D_001B5984;
extern int D_001B5990;
extern unsigned int D_001B5988;
extern int D_001B59B0;
extern Row D_001B59B8[];
extern unsigned short D_001B597C;
extern unsigned short D_001B5980;
extern char *D_001B5998;
extern char *D_001B599C;
extern char D_0027B4C0[];
extern char D_0027B4F8[];

extern void func_094428(void *p);
extern void func_096550(int mode, float *offsets);
extern void func_0B83B8(int a);
extern void func_09C038(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_096370(unsigned int a);
extern void func_098C00(void *p);
extern int func_09BE08(int a, unsigned short *r, float f);
extern int func_095D20(unsigned short *r);
extern void func_098148(short x, short y, char *text, float sx, float sy);
extern void func_097258(short x, short y, char *text, float sx, float sy);
extern void func_0987F8(short x, short y, char *text, float sx, float sy);

void func_0C5148(void)
{
    union Bounds { unsigned int edge[4]; unsigned short half[8]; } left, right;
    char text[512];
    float scale;
    unsigned int available;

    if (D_001B59A4 != 0) return;
    func_094428(D_0027B4C0);
    func_096550(2, 0);
    if (D_001B5984 == 0) return;
    func_0B83B8(0x10);
    func_09C038(D_001B59B8[D_001B59B0].panel, 0xEF, 0x87, D_001B59B8[D_001B59B0].caption, 0xFFFFFFFF, 0.0f);
    func_096370(0xFFFFFFFF);
    func_098C00(D_0027B4F8);
    if (D_001B5990 != 0) return;
    switch (D_001B5988) {
    case 2:
        func_09BE08(D_001B59B8[D_001B59B0].singleSlot, left.half, 0.0f);
        func_098148(func_095D20(left.half), left.half[6] + D_001B5980, D_001B599C, 0.9f, 0.9f);
        break;
    case 1:
        func_09BE08(D_001B59B8[D_001B59B0].singleSlot, left.half, 0.0f);
        func_098148(func_095D20(left.half), left.half[6] + D_001B5980, D_001B5998, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        scale = 0.9f;
        func_09BE08(D_001B59B8[D_001B59B0].leftSlot, left.half, 0.0f);
        func_09BE08(D_001B59B8[D_001B59B0].rightSlot, right.half, 0.0f);
        available = right.edge[2] - left.edge[0] - 4;
        sprintf(text, D_PAL_L18_001CC1D0, D_001B5998, D_001B599C);
        if (available < func_096F78(text))
            scale = 0.7f;
        func_097258(left.half[0] + D_001B597C, left.half[6] + D_001B5980, D_001B5998, scale, scale);
        func_09BE08(D_001B59B8[D_001B59B0].rightSlot, left.half, 0.0f);
        func_0987F8(right.half[4] + D_001B597C, right.half[6] + D_001B5980, D_001B599C, scale, scale);
        break;
    }
}
