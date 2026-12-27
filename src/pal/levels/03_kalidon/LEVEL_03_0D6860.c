/* RAC5 role
 * Symbol: func_0D6860
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Message panel
 * Confidence: medium
 * Behavior: Draws the panel and its captions, shrinking paired labels
 *   when space is limited.
 * Evidence: The combined width is compared with the slot span minus
 *   four. The original name is unknown.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0D76C8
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
extern unsigned int func_0A95F8(char *text);
extern const char D_PAL_L03_0022EE10[];
extern int D_0021ECF4;
extern int D_0021ECD4;
extern int D_0021ECE0;
extern unsigned int D_0021ECD8;
extern int D_0021ED00;
extern Row D_0021ED08[];
extern unsigned short D_0021ECCC;
extern unsigned short D_0021ECD0;
extern char *D_0021ECE8;
extern char *D_0021ECEC;
extern char D_00347F40[];
extern char D_00347F78[];

extern void func_0A6000(void *p);
extern void func_0A8C00(int mode, float *offsets);
extern void func_0C9E00(int a);
extern void func_0AE6B8(unsigned int id, int x, int y, int text, unsigned int color, float scale);
extern void func_0A8A20(unsigned int a);
extern void func_0AB280(void *p);
extern int func_0AE488(int a, unsigned short *r, float f);
extern int func_0A8400(unsigned short *r);
extern void func_0AA7C8(short x, short y, char *text, float sx, float sy);
extern void func_0A98D8(short x, short y, char *text, float sx, float sy);
extern void func_0AAE78(short x, short y, char *text, float sx, float sy);

void func_0D6860(void)
{
    union Bounds { unsigned int edge[4]; unsigned short half[8]; } left, right;
    char text[512];
    float scale;
    unsigned int available;

    if (D_0021ECF4 != 0) return;
    func_0A6000(D_00347F40);
    func_0A8C00(2, 0);
    if (D_0021ECD4 == 0) return;
    func_0C9E00(0x10);
    func_0AE6B8(D_0021ED08[D_0021ED00].panel, 0xEF, 0x87, D_0021ED08[D_0021ED00].caption, 0xFFFFFFFF, 0.0f);
    func_0A8A20(0xFFFFFFFF);
    func_0AB280(D_00347F78);
    if (D_0021ECE0 != 0) return;
    switch (D_0021ECD8) {
    case 2:
        func_0AE488(D_0021ED08[D_0021ED00].singleSlot, left.half, 0.0f);
        func_0AA7C8(func_0A8400(left.half), left.half[6] + D_0021ECD0, D_0021ECEC, 0.9f, 0.9f);
        break;
    case 1:
        func_0AE488(D_0021ED08[D_0021ED00].singleSlot, left.half, 0.0f);
        func_0AA7C8(func_0A8400(left.half), left.half[6] + D_0021ECD0, D_0021ECE8, 0.9f, 0.9f);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        scale = 0.9f;
        func_0AE488(D_0021ED08[D_0021ED00].leftSlot, left.half, 0.0f);
        func_0AE488(D_0021ED08[D_0021ED00].rightSlot, right.half, 0.0f);
        available = right.edge[2] - left.edge[0] - 4;
        sprintf(text, D_PAL_L03_0022EE10, D_0021ECE8, D_0021ECEC);
        if (available < func_0A95F8(text))
            scale = 0.7f;
        func_0A98D8(left.half[0] + D_0021ECCC, left.half[6] + D_0021ECD0, D_0021ECE8, scale, scale);
        func_0AE488(D_0021ED08[D_0021ED00].rightSlot, left.half, 0.0f);
        func_0AAE78(right.half[4] + D_0021ECCC, right.half[6] + D_0021ECD0, D_0021ECEC, scale, scale);
        break;
    }
}
