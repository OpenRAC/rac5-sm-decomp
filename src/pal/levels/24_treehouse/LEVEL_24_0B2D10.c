/* RAC5 role
 * Symbol: func_0B2D10
 * Name: DrawMessagePanel
 * Kind: descriptive
 * Subsystem: HUD / Text panel
 * Confidence: high
 * Behavior: Draws the message panel of one slot. It first applies the screen
 *   offset for the slot. The text panel is drawn while the timer of the slot
 *   runs, and only during every other 8 ticks when the slot is set to blink.
 *   While the timer runs it also draws one sprite at the left and one at the
 *   right edge of the panel, at half its height, and when the slot is marked
 *   as newly opened it clears that mark, sets a second one and plays sound 10.
 * Evidence: LEVEL_01_0B9200 lays out the same panels D_002F4808 and picks
 *   the two sprite numbers in D_001CD640 and D_001CD648, and LEVEL_01_0B8E68
 *   counts down the timers in D_001CD428. func_0A4D78 draws a text panel,
 *   func_0A8C78 a sprite and func_0AF8B0 plays a sound by index. What the mark
 *   in D_001CD660 is used for is not known.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0B3968
 */

/* LEVEL_24.REL:0x0B3968 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
    char pad_10[0x54 - 0x10];
} Panel;

extern unsigned int D_001CD428[];
extern unsigned char D_001CD430[];
extern int D_001CD640[];
extern int D_001CD648[];
extern unsigned char D_001CD658[];
extern unsigned char D_001CD660[];
extern Panel D_002F4808[];

extern float *func_0AE6E0(int index);
extern void func_0A26F8(int mode, float *offset);
typedef struct {
    char pad[0x3C];
    int language;
} Settings;
extern Settings *D_001C4C2C;
extern void func_0A54E0(Panel *panel, float sx, float sy);
extern int func_0A1F28(char *record);
extern void func_0A8C78(unsigned int item, unsigned char mode, int x, int y, float scale_x, float scale_y, float angle, unsigned int color, float amount);
extern int func_0AF8B0(int index);

static __inline__ void DrawSprite(int item, int x, int y)
{
    func_0A8C78(item, 1, x, y, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0B2D10(int slot)
{
    func_0A26F8(slot, func_0AE6E0(4));
    if ((!D_001CD430[slot] && D_001CD428[slot]) || (D_001CD430[slot] && (D_001CD428[slot] & 8)))
    {
        float scale = 1.0f;
        if (D_001C4C2C->language == 4)
            scale = 0.9f;
        func_0A54E0(&D_002F4808[slot], scale, scale);
    }
    if (D_001CD428[slot]) {
        DrawSprite(D_001CD640[slot], D_002F4808[slot].left + 1, func_0A1F28((char *)&D_002F4808[slot]));
        DrawSprite(D_001CD648[slot], D_002F4808[slot].right - 1, func_0A1F28((char *)&D_002F4808[slot]));
        if (D_001CD658[slot]) {
            D_001CD658[slot] = 0;
            D_001CD660[slot] = 1;
            func_0AF8B0(10);
        }
    }
}
