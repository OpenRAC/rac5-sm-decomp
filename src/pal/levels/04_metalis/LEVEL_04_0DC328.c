/* RAC5 role
 * Symbol: func_0DC328
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the panel and its captions, shrinking paired labels
 *   when space is limited.
 * Evidence: The combined width is compared with the slot span minus
 *   four. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0DD188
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
extern unsigned int func_0AEAC8(char *text);
extern const char D_PAL_L04_0022F810[];
extern int D_0021FB34;
extern int D_0021FB14;
extern int D_0021FB20;
extern unsigned int D_0021FB18;
extern int D_0021FB40;
extern Row D_0021FB48[];
extern unsigned short D_0021FB0C;
extern unsigned short D_0021FB10;
extern char *D_0021FB28;
extern char *D_0021FB2C;
extern char D_003478C0[];
extern char D_003478F8[];

extern void func_0AB490(void *p);
extern void func_0AE0D0(int mode, float *offsets);
extern void func_0CF830(int a);
extern void func_0B3B88(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_0ADEF0(unsigned int a);
extern void func_0B0750(void *p);
extern int func_0B3958(int a, unsigned short *r, float f);
extern int func_0AD890(unsigned short *r);
extern void func_0AFC98(short x, short y, char *text, float sx, float sy);
extern void func_0AEDA8(short x, short y, char *text, float sx, float sy);
extern void func_0B0348(short x, short y, char *text, float sx, float sy);

void func_0DC328(void)
{
    union Bounds { unsigned int edge[4]; unsigned short half[8]; } left, right;
    char text[512];
    float scale;
    unsigned int available;

    if (D_0021FB34 != 0) return;
    func_0AB490(D_003478C0);
    func_0AE0D0(2, 0);
    if (D_0021FB14 == 0) return;
    func_0CF830(0x10);
    func_0B3B88(D_0021FB48[D_0021FB40].panel, 0xEF, 0x87, D_0021FB48[D_0021FB40].caption, 0xFFFFFFFF, 0.0f);
    func_0ADEF0(0xFFFFFFFF);
    func_0B0750(D_003478F8);
    if (D_0021FB20 != 0) return;
    switch (D_0021FB18) {
    case 2:
        func_0B3958(D_0021FB48[D_0021FB40].singleSlot, left.half, 0.0f);
        func_0AFC98(func_0AD890(left.half), left.half[6] + D_0021FB10, D_0021FB2C, 0.9f, 0.9f);
        break;
    case 1:
        func_0B3958(D_0021FB48[D_0021FB40].singleSlot, left.half, 0.0f);
        func_0AFC98(func_0AD890(left.half), left.half[6] + D_0021FB10, D_0021FB28, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        scale = 0.9f;
        func_0B3958(D_0021FB48[D_0021FB40].leftSlot, left.half, 0.0f);
        func_0B3958(D_0021FB48[D_0021FB40].rightSlot, right.half, 0.0f);
        available = right.edge[2] - left.edge[0] - 4;
        sprintf(text, D_PAL_L04_0022F810, D_0021FB28, D_0021FB2C);
        if (available < func_0AEAC8(text))
            scale = 0.7f;
        func_0AEDA8(left.half[0] + D_0021FB0C, left.half[6] + D_0021FB10, D_0021FB28, scale, scale);
        func_0B3958(D_0021FB48[D_0021FB40].rightSlot, left.half, 0.0f);
        func_0B0348(right.half[4] + D_0021FB0C, right.half[6] + D_0021FB10, D_0021FB2C, scale, scale);
        break;
    }
}
