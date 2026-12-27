/* RAC5 role
 * Symbol: func_0BEC60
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
 * Evidence: LEVEL_01_0B9200 lays out the same panels D_00343148 and picks
 *   the two sprite numbers in D_00215E80 and D_00215E88, and LEVEL_01_0B8E68
 *   counts down the timers in D_00215C68. func_0B0750 draws a text panel,
 *   func_0B4650 a sprite and func_0BB828 plays a sound by index. What the mark
 *   in D_00215EA0 is used for is not known.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0BF918
 */

/* LEVEL_04.REL:0x0BF918 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
    char pad_10[0x54 - 0x10];
} Panel;

extern unsigned int D_00215C68[];
extern unsigned char D_00215C70[];
extern int D_00215E80[];
extern int D_00215E88[];
extern unsigned char D_00215E98[];
extern unsigned char D_00215EA0[];
extern Panel D_00343148[];

extern float *func_0BA558(int index);
extern void func_0AE0D0(int mode, float *offset);
typedef struct {
    char pad[0x3C];
    int language;
} Settings;
extern Settings *D_0020D12C;
extern void func_0B0EB8(Panel *panel, float sx, float sy);
extern int func_0AD8C0(char *record);
extern void func_0B4650(unsigned int item, unsigned char mode, int x, int y, float scale_x, float scale_y, float angle, unsigned int color, float amount);
extern int func_0BB828(int index);

static __inline__ void DrawSprite(int item, int x, int y)
{
    func_0B4650(item, 1, x, y, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0BEC60(int slot)
{
    func_0AE0D0(slot, func_0BA558(4));
    if ((!D_00215C70[slot] && D_00215C68[slot]) || (D_00215C70[slot] && (D_00215C68[slot] & 8)))
    {
        float scale = 1.0f;
        if (D_0020D12C->language == 4)
            scale = 0.9f;
        func_0B0EB8(&D_00343148[slot], scale, scale);
    }
    if (D_00215C68[slot]) {
        DrawSprite(D_00215E80[slot], D_00343148[slot].left + 1, func_0AD8C0((char *)&D_00343148[slot]));
        DrawSprite(D_00215E88[slot], D_00343148[slot].right - 1, func_0AD8C0((char *)&D_00343148[slot]));
        if (D_00215E98[slot]) {
            D_00215E98[slot] = 0;
            D_00215EA0[slot] = 1;
            func_0BB828(10);
        }
    }
}
