/* RAC5 role
 * Symbol: func_0BB4E0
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
 * Evidence: LEVEL_01_0B9200 lays out the same panels D_0033E248 and picks
 *   the two sprite numbers in D_00210CC0 and D_00210CC8, and LEVEL_01_0B8E68
 *   counts down the timers in D_00210AA8. func_0AD500 draws a text panel,
 *   func_0B1400 a sprite and func_0B8080 plays a sound by index. What the mark
 *   in D_00210CE0 is used for is not known.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0BC198
 */

/* LEVEL_07.REL:0x0BC198 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
    char pad_10[0x54 - 0x10];
} Panel;

extern unsigned int D_00210AA8[];
extern unsigned char D_00210AB0[];
extern int D_00210CC0[];
extern int D_00210CC8[];
extern unsigned char D_00210CD8[];
extern unsigned char D_00210CE0[];
extern Panel D_0033E248[];

extern float *func_0B6EC8(int index);
extern void func_0AAE80(int mode, float *offset);
typedef struct {
    char pad[0x3C];
    int language;
} Settings;
extern Settings *D_002082AC;
extern void func_0ADC68(Panel *panel, float sx, float sy);
extern int func_0AA6B0(char *record);
extern void func_0B1400(unsigned int item, unsigned char mode, int x, int y, float scale_x, float scale_y, float angle, unsigned int color, float amount);
extern int func_0B8080(int index);

static __inline__ void DrawSprite(int item, int x, int y)
{
    func_0B1400(item, 1, x, y, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0BB4E0(int slot)
{
    func_0AAE80(slot, func_0B6EC8(4));
    if ((!D_00210AB0[slot] && D_00210AA8[slot]) || (D_00210AB0[slot] && (D_00210AA8[slot] & 8)))
    {
        float scale = 1.0f;
        if (D_002082AC->language == 4)
            scale = 0.9f;
        func_0ADC68(&D_0033E248[slot], scale, scale);
    }
    if (D_00210AA8[slot]) {
        DrawSprite(D_00210CC0[slot], D_0033E248[slot].left + 1, func_0AA6B0((char *)&D_0033E248[slot]));
        DrawSprite(D_00210CC8[slot], D_0033E248[slot].right - 1, func_0AA6B0((char *)&D_0033E248[slot]));
        if (D_00210CD8[slot]) {
            D_00210CD8[slot] = 0;
            D_00210CE0[slot] = 1;
            func_0B8080(10);
        }
    }
}
