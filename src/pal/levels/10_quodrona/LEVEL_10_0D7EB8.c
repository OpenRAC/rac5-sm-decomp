/* RAC5 role
 * Symbol: func_0D7EB8
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the panel and its captions, shrinking paired labels
 *   when space is limited.
 * Evidence: The combined width is compared with the slot span minus
 *   four. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0D8D20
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
extern unsigned int func_0AA990(char *text);
extern const char D_PAL_L10_0021EE90[];
extern int D_0020F674;
extern int D_0020F654;
extern int D_0020F660;
extern unsigned int D_0020F658;
extern int D_0020F680;
extern Row D_0020F688[];
extern unsigned short D_0020F64C;
extern unsigned short D_0020F650;
extern char *D_0020F668;
extern char *D_0020F66C;
extern char D_003364C0[];
extern char D_003364F8[];

extern void func_0A7398(void *p);
extern void func_0A9F98(int mode, float *offsets);
extern void func_0CB458(int a);
extern void func_0AFA50(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_0A9DB8(unsigned int a);
extern void func_0AC618(void *p);
extern int func_0AF820(int a, unsigned short *r, float f);
extern int func_0A9798(unsigned short *r);
extern void func_0ABB60(short x, short y, char *text, float sx, float sy);
extern void func_0AAC70(short x, short y, char *text, float sx, float sy);
extern void func_0AC210(short x, short y, char *text, float sx, float sy);

void func_0D7EB8(void)
{
    union Bounds { unsigned int edge[4]; unsigned short half[8]; } left, right;
    char text[512];
    float scale;
    unsigned int available;

    if (D_0020F674 != 0) return;
    func_0A7398(D_003364C0);
    func_0A9F98(2, 0);
    if (D_0020F654 == 0) return;
    func_0CB458(0x10);
    func_0AFA50(D_0020F688[D_0020F680].panel, 0xEF, 0x87, D_0020F688[D_0020F680].caption, 0xFFFFFFFF, 0.0f);
    func_0A9DB8(0xFFFFFFFF);
    func_0AC618(D_003364F8);
    if (D_0020F660 != 0) return;
    switch (D_0020F658) {
    case 2:
        func_0AF820(D_0020F688[D_0020F680].singleSlot, left.half, 0.0f);
        func_0ABB60(func_0A9798(left.half), left.half[6] + D_0020F650, D_0020F66C, 0.9f, 0.9f);
        break;
    case 1:
        func_0AF820(D_0020F688[D_0020F680].singleSlot, left.half, 0.0f);
        func_0ABB60(func_0A9798(left.half), left.half[6] + D_0020F650, D_0020F668, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        scale = 0.9f;
        func_0AF820(D_0020F688[D_0020F680].leftSlot, left.half, 0.0f);
        func_0AF820(D_0020F688[D_0020F680].rightSlot, right.half, 0.0f);
        available = right.edge[2] - left.edge[0] - 4;
        sprintf(text, D_PAL_L10_0021EE90, D_0020F668, D_0020F66C);
        if (available < func_0AA990(text))
            scale = 0.7f;
        func_0AAC70(left.half[0] + D_0020F64C, left.half[6] + D_0020F650, D_0020F668, scale, scale);
        func_0AF820(D_0020F688[D_0020F680].rightSlot, left.half, 0.0f);
        func_0AC210(right.half[4] + D_0020F64C, right.half[6] + D_0020F650, D_0020F66C, scale, scale);
        break;
    }
}
