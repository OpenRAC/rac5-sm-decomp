/* RAC5 role
 * Symbol: func_0D8AD8
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the panel and its captions, shrinking paired labels
 *   when space is limited.
 * Evidence: The combined width is compared with the slot span minus
 *   four. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0D9940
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
extern unsigned int func_0AB878(char *text);
extern const char D_PAL_L07_0022AC10[];
extern int D_0021A974;
extern int D_0021A954;
extern int D_0021A960;
extern unsigned int D_0021A958;
extern int D_0021A980;
extern Row D_0021A988[];
extern unsigned short D_0021A94C;
extern unsigned short D_0021A950;
extern char *D_0021A968;
extern char *D_0021A96C;
extern char D_003429C0[];
extern char D_003429F8[];

extern void func_0A8280(void *p);
extern void func_0AAE80(int mode, float *offsets);
extern void func_0CC078(int a);
extern void func_0B0938(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_0AACA0(unsigned int a);
extern void func_0AD500(void *p);
extern int func_0B0708(int a, unsigned short *r, float f);
extern int func_0AA680(unsigned short *r);
extern void func_0ACA48(short x, short y, char *text, float sx, float sy);
extern void func_0ABB58(short x, short y, char *text, float sx, float sy);
extern void func_0AD0F8(short x, short y, char *text, float sx, float sy);

void func_0D8AD8(void)
{
    union Bounds { unsigned int edge[4]; unsigned short half[8]; } left, right;
    char text[512];
    float scale;
    unsigned int available;

    if (D_0021A974 != 0) return;
    func_0A8280(D_003429C0);
    func_0AAE80(2, 0);
    if (D_0021A954 == 0) return;
    func_0CC078(0x10);
    func_0B0938(D_0021A988[D_0021A980].panel, 0xEF, 0x87, D_0021A988[D_0021A980].caption, 0xFFFFFFFF, 0.0f);
    func_0AACA0(0xFFFFFFFF);
    func_0AD500(D_003429F8);
    if (D_0021A960 != 0) return;
    switch (D_0021A958) {
    case 2:
        func_0B0708(D_0021A988[D_0021A980].singleSlot, left.half, 0.0f);
        func_0ACA48(func_0AA680(left.half), left.half[6] + D_0021A950, D_0021A96C, 0.9f, 0.9f);
        break;
    case 1:
        func_0B0708(D_0021A988[D_0021A980].singleSlot, left.half, 0.0f);
        func_0ACA48(func_0AA680(left.half), left.half[6] + D_0021A950, D_0021A968, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        scale = 0.9f;
        func_0B0708(D_0021A988[D_0021A980].leftSlot, left.half, 0.0f);
        func_0B0708(D_0021A988[D_0021A980].rightSlot, right.half, 0.0f);
        available = right.edge[2] - left.edge[0] - 4;
        sprintf(text, D_PAL_L07_0022AC10, D_0021A968, D_0021A96C);
        if (available < func_0AB878(text))
            scale = 0.7f;
        func_0ABB58(left.half[0] + D_0021A94C, left.half[6] + D_0021A950, D_0021A968, scale, scale);
        func_0B0708(D_0021A988[D_0021A980].rightSlot, left.half, 0.0f);
        func_0AD0F8(right.half[4] + D_0021A94C, right.half[6] + D_0021A950, D_0021A96C, scale, scale);
        break;
    }
}
