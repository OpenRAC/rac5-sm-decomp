/* RAC5 role
 * Symbol: func_0B06A0
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the panel and its captions, shrinking paired labels
 *   when space is limited.
 * Evidence: The combined width is compared with the slot span minus
 *   four. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0B1408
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
extern unsigned int func_082660(char *text);
extern const char D_PAL_L20_0012BAD0[];
extern int D_00116C04;
extern int D_00116BE4;
extern int D_00116BF0;
extern unsigned int D_00116BE8;
extern int D_00116C10;
extern Row D_00116C18[];
extern unsigned short D_00116BDC;
extern unsigned short D_00116BE0;
extern char *D_00116BF8;
extern char *D_00116BFC;
extern char D_0019E980[];
extern char D_0019E9B8[];

extern void func_07FB10(void *p);
extern void func_081C38(int mode, float *offsets);
extern void func_0A3910(int a);
extern void func_087720(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_081A58(unsigned int a);
extern void func_0842E8(void *p);
extern int func_0874F0(int a, unsigned short *r, float f);
extern int func_081408(unsigned short *r);
extern void func_083830(short x, short y, char *text, float sx, float sy);
extern void func_082940(short x, short y, char *text, float sx, float sy);
extern void func_083EE0(short x, short y, char *text, float sx, float sy);

void func_0B06A0(void)
{
    union Bounds { unsigned int edge[4]; unsigned short half[8]; } left, right;
    char text[512];
    float scale;
    unsigned int available;

    if (D_00116C04 != 0) return;
    func_07FB10(D_0019E980);
    func_081C38(2, 0);
    if (D_00116BE4 == 0) return;
    func_0A3910(0x10);
    func_087720(D_00116C18[D_00116C10].panel, 0xEF, 0x87, D_00116C18[D_00116C10].caption, 0xFFFFFFFF, 0.0f);
    func_081A58(0xFFFFFFFF);
    func_0842E8(D_0019E9B8);
    if (D_00116BF0 != 0) return;
    switch (D_00116BE8) {
    case 2:
        func_0874F0(D_00116C18[D_00116C10].singleSlot, left.half, 0.0f);
        func_083830(func_081408(left.half), left.half[6] + D_00116BE0, D_00116BFC, 0.9f, 0.9f);
        break;
    case 1:
        func_0874F0(D_00116C18[D_00116C10].singleSlot, left.half, 0.0f);
        func_083830(func_081408(left.half), left.half[6] + D_00116BE0, D_00116BF8, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        scale = 0.9f;
        func_0874F0(D_00116C18[D_00116C10].leftSlot, left.half, 0.0f);
        func_0874F0(D_00116C18[D_00116C10].rightSlot, right.half, 0.0f);
        available = right.edge[2] - left.edge[0] - 4;
        sprintf(text, D_PAL_L20_0012BAD0, D_00116BF8, D_00116BFC);
        if (available < func_082660(text))
            scale = 0.7f;
        func_082940(left.half[0] + D_00116BDC, left.half[6] + D_00116BE0, D_00116BF8, scale, scale);
        func_0874F0(D_00116C18[D_00116C10].rightSlot, left.half, 0.0f);
        func_083EE0(right.half[4] + D_00116BDC, right.half[6] + D_00116BE0, D_00116BFC, scale, scale);
        break;
    }
}
