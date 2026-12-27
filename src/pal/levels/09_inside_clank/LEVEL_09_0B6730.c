/* RAC5 role
 * Symbol: func_0B6730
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
 * Evidence: LEVEL_01_0B9200 lays out the same panels D_003100C8 and picks
 *   the two sprite numbers in D_001E67C0 and D_001E67C8, and LEVEL_01_0B8E68
 *   counts down the timers in D_001E65A8. func_0A87B0 draws a text panel,
 *   func_0AC6B0 a sprite and func_0B32D0 plays a sound by index. What the mark
 *   in D_001E67E0 is used for is not known.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0B73E8
 */

/* LEVEL_09.REL:0x0B73E8 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
    char pad_10[0x54 - 0x10];
} Panel;

extern unsigned int D_001E65A8[];
extern unsigned char D_001E65B0[];
extern int D_001E67C0[];
extern int D_001E67C8[];
extern unsigned char D_001E67D8[];
extern unsigned char D_001E67E0[];
extern Panel D_003100C8[];

extern float *func_0B2118(int index);
extern void func_0A6130(int mode, float *offset);
typedef struct {
    char pad[0x3C];
    int language;
} Settings;
extern Settings *D_001DDDAC;
extern void func_0A8F18(Panel *panel, float sx, float sy);
extern int func_0A5960(char *record);
extern void func_0AC6B0(unsigned int item, unsigned char mode, int x, int y, float scale_x, float scale_y, float angle, unsigned int color, float amount);
extern int func_0B32D0(int index);

static __inline__ void DrawSprite(int item, int x, int y)
{
    func_0AC6B0(item, 1, x, y, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0B6730(int slot)
{
    func_0A6130(slot, func_0B2118(4));
    if ((!D_001E65B0[slot] && D_001E65A8[slot]) || (D_001E65B0[slot] && (D_001E65A8[slot] & 8)))
    {
        float scale = 1.0f;
        if (D_001DDDAC->language == 4)
            scale = 0.9f;
        func_0A8F18(&D_003100C8[slot], scale, scale);
    }
    if (D_001E65A8[slot]) {
        DrawSprite(D_001E67C0[slot], D_003100C8[slot].left + 1, func_0A5960((char *)&D_003100C8[slot]));
        DrawSprite(D_001E67C8[slot], D_003100C8[slot].right - 1, func_0A5960((char *)&D_003100C8[slot]));
        if (D_001E67D8[slot]) {
            D_001E67D8[slot] = 0;
            D_001E67E0[slot] = 1;
            func_0B32D0(10);
        }
    }
}
