/* RAC5 role
 * Symbol: func_0C4FB8
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the panel and its captions, shrinking paired labels
 *   when space is limited.
 * Evidence: The combined width is compared with the slot span minus
 *   four. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0C5DB0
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
extern unsigned int func_097E88(char *text);
extern const char D_PAL_L22_00173110[];
extern int D_001659F4;
extern int D_001659D4;
extern int D_001659E0;
extern unsigned int D_001659D8;
extern int D_00165A00;
extern Row D_00165A08[];
extern unsigned short D_001659CC;
extern unsigned short D_001659D0;
extern char *D_001659E8;
extern char *D_001659EC;
extern char D_00282C80[];
extern char D_00282CB8[];

extern void func_094890(void *p);
extern void func_097490(int mode, float *offsets);
extern void func_0B8560(int a);
extern void func_09CF48(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_0972B0(unsigned int a);
extern void func_099B10(void *p);
extern int func_09CD18(int a, unsigned short *r, float f);
extern int func_096C90(unsigned short *r);
extern void func_099058(short x, short y, char *text, float sx, float sy);
extern void func_098168(short x, short y, char *text, float sx, float sy);
extern void func_099708(short x, short y, char *text, float sx, float sy);

void func_0C4FB8(void)
{
    union Bounds { unsigned int edge[4]; unsigned short half[8]; } left, right;
    char text[512];
    float scale;
    unsigned int available;

    if (D_001659F4 != 0) return;
    func_094890(D_00282C80);
    func_097490(2, 0);
    if (D_001659D4 == 0) return;
    func_0B8560(0x10);
    func_09CF48(D_00165A08[D_00165A00].panel, 0xEF, 0x87, D_00165A08[D_00165A00].caption, 0xFFFFFFFF, 0.0f);
    func_0972B0(0xFFFFFFFF);
    func_099B10(D_00282CB8);
    if (D_001659E0 != 0) return;
    switch (D_001659D8) {
    case 2:
        func_09CD18(D_00165A08[D_00165A00].singleSlot, left.half, 0.0f);
        func_099058(func_096C90(left.half), left.half[6] + D_001659D0, D_001659EC, 0.9f, 0.9f);
        break;
    case 1:
        func_09CD18(D_00165A08[D_00165A00].singleSlot, left.half, 0.0f);
        func_099058(func_096C90(left.half), left.half[6] + D_001659D0, D_001659E8, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        scale = 0.9f;
        func_09CD18(D_00165A08[D_00165A00].leftSlot, left.half, 0.0f);
        func_09CD18(D_00165A08[D_00165A00].rightSlot, right.half, 0.0f);
        available = right.edge[2] - left.edge[0] - 4;
        sprintf(text, D_PAL_L22_00173110, D_001659E8, D_001659EC);
        if (available < func_097E88(text))
            scale = 0.7f;
        func_098168(left.half[0] + D_001659CC, left.half[6] + D_001659D0, D_001659E8, scale, scale);
        func_09CD18(D_00165A08[D_00165A00].rightSlot, left.half, 0.0f);
        func_099708(right.half[4] + D_001659CC, right.half[6] + D_001659D0, D_001659EC, scale, scale);
        break;
    }
}
