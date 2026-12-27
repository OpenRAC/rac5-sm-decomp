/* RAC5 role
 * Symbol: func_092A00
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
 * Evidence: LEVEL_01_0B9200 lays out the same panels D_0019A0C8 and picks
 *   the two sprite numbers in D_0010D120 and D_0010D128, and LEVEL_01_0B8E68
 *   counts down the timers in D_0010CF08. func_0842E8 draws a text panel,
 *   func_0881E8 a sprite and func_08F6B0 plays a sound by index. What the mark
 *   in D_0010D140 is used for is not known.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0935E0
 */

/* LEVEL_20.REL:0x0935E0 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
    char pad_10[0x54 - 0x10];
} Panel;

extern unsigned int D_0010CF08[];
extern unsigned char D_0010CF10[];
extern int D_0010D120[];
extern int D_0010D128[];
extern unsigned char D_0010D138[];
extern unsigned char D_0010D140[];
extern Panel D_0019A0C8[];

extern float *func_08E3C0(int index);
extern void func_081C38(int mode, float *offset);
typedef struct {
    char pad[0x3C];
    int language;
} Settings;
extern Settings *D_00104194;
extern void func_084A50(Panel *panel, float sx, float sy);
extern int func_081438(char *record);
extern void func_0881E8(unsigned int item, unsigned char mode, int x, int y, float scale_x, float scale_y, float angle, unsigned int color, float amount);
extern int func_08F6B0(int index);

static __inline__ void DrawSprite(int item, int x, int y)
{
    func_0881E8(item, 1, x, y, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_092A00(int slot)
{
    func_081C38(slot, func_08E3C0(4));
    if ((!D_0010CF10[slot] && D_0010CF08[slot]) || (D_0010CF10[slot] && (D_0010CF08[slot] & 8)))
    {
        float scale = 1.0f;
        if (D_00104194->language == 4)
            scale = 0.9f;
        func_084A50(&D_0019A0C8[slot], scale, scale);
    }
    if (D_0010CF08[slot]) {
        DrawSprite(D_0010D120[slot], D_0019A0C8[slot].left + 1, func_081438((char *)&D_0019A0C8[slot]));
        DrawSprite(D_0010D128[slot], D_0019A0C8[slot].right - 1, func_081438((char *)&D_0019A0C8[slot]));
        if (D_0010D138[slot]) {
            D_0010D138[slot] = 0;
            D_0010D140[slot] = 1;
            func_08F6B0(10);
        }
    }
}
