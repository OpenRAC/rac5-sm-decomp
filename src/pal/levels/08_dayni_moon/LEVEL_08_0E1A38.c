/* RAC5 role
 * Symbol: func_0E1A38
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the panel and its captions, shrinking paired labels
 *   when space is limited.
 * Evidence: The combined width is compared with the slot span minus
 *   four. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0E2898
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
extern unsigned int func_0B41B0(char *text);
extern const char D_PAL_L08_0025FB90[];
extern int D_0024F534;
extern int D_0024F514;
extern int D_0024F520;
extern unsigned int D_0024F518;
extern int D_0024F540;
extern Row D_0024F548[];
extern unsigned short D_0024F50C;
extern unsigned short D_0024F510;
extern char *D_0024F528;
extern char *D_0024F52C;
extern char D_0037C340[];
extern char D_0037C378[];

extern void func_0B0B78(void *p);
extern void func_0B37B8(int mode, float *offsets);
extern void func_0D4F40(int a);
extern void func_0B9270(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_0B35D8(unsigned int a);
extern void func_0B5E38(void *p);
extern int func_0B9040(int a, unsigned short *r, float f);
extern int func_0B2F78(unsigned short *r);
extern void func_0B5380(short x, short y, char *text, float sx, float sy);
extern void func_0B4490(short x, short y, char *text, float sx, float sy);
extern void func_0B5A30(short x, short y, char *text, float sx, float sy);

void func_0E1A38(void)
{
    union Bounds { unsigned int edge[4]; unsigned short half[8]; } left, right;
    char text[512];
    float scale;
    unsigned int available;

    if (D_0024F534 != 0) return;
    func_0B0B78(D_0037C340);
    func_0B37B8(2, 0);
    if (D_0024F514 == 0) return;
    func_0D4F40(0x10);
    func_0B9270(D_0024F548[D_0024F540].panel, 0xEF, 0x87, D_0024F548[D_0024F540].caption, 0xFFFFFFFF, 0.0f);
    func_0B35D8(0xFFFFFFFF);
    func_0B5E38(D_0037C378);
    if (D_0024F520 != 0) return;
    switch (D_0024F518) {
    case 2:
        func_0B9040(D_0024F548[D_0024F540].singleSlot, left.half, 0.0f);
        func_0B5380(func_0B2F78(left.half), left.half[6] + D_0024F510, D_0024F52C, 0.9f, 0.9f);
        break;
    case 1:
        func_0B9040(D_0024F548[D_0024F540].singleSlot, left.half, 0.0f);
        func_0B5380(func_0B2F78(left.half), left.half[6] + D_0024F510, D_0024F528, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        scale = 0.9f;
        func_0B9040(D_0024F548[D_0024F540].leftSlot, left.half, 0.0f);
        func_0B9040(D_0024F548[D_0024F540].rightSlot, right.half, 0.0f);
        available = right.edge[2] - left.edge[0] - 4;
        sprintf(text, D_PAL_L08_0025FB90, D_0024F528, D_0024F52C);
        if (available < func_0B41B0(text))
            scale = 0.7f;
        func_0B4490(left.half[0] + D_0024F50C, left.half[6] + D_0024F510, D_0024F528, scale, scale);
        func_0B9040(D_0024F548[D_0024F540].rightSlot, left.half, 0.0f);
        func_0B5A30(right.half[4] + D_0024F50C, right.half[6] + D_0024F510, D_0024F52C, scale, scale);
        break;
    }
}
