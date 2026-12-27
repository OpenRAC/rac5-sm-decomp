/* RAC5 role
 * Symbol: func_099AC8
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
 * Evidence: LEVEL_01_0B9200 lays out the same panels D_00240188 and picks
 *   the two sprite numbers in D_00151640 and D_00151648, and LEVEL_01_0B8E68
 *   counts down the timers in D_00151428. func_08BDC8 draws a text panel,
 *   func_08FCC8 a sprite and func_096530 plays a sound by index. What the mark
 *   in D_00151660 is used for is not known.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x09A6D0, LEVEL_21.REL + 0x09A6D0
 */

/* LEVEL_15.REL:0x09A6D0 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
    char pad_10[0x54 - 0x10];
} Panel;

extern unsigned int D_00151428[];
extern unsigned char D_00151430[];
extern int D_00151640[];
extern int D_00151648[];
extern unsigned char D_00151658[];
extern unsigned char D_00151660[];
extern Panel D_00240188[];

extern float *func_095420(int index);
extern void func_089748(int mode, float *offset);
typedef struct {
    char pad[0x3C];
    int language;
} Settings;
extern Settings *D_00148C2C;
extern void func_08C530(Panel *panel, float sx, float sy);
extern int func_088F78(char *record);
extern void func_08FCC8(unsigned int item, unsigned char mode, int x, int y, float scale_x, float scale_y, float angle, unsigned int color, float amount);
extern int func_096530(int index);

static __inline__ void DrawSprite(int item, int x, int y)
{
    func_08FCC8(item, 1, x, y, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_099AC8(int slot)
{
    func_089748(slot, func_095420(4));
    if ((!D_00151430[slot] && D_00151428[slot]) || (D_00151430[slot] && (D_00151428[slot] & 8)))
    {
        float scale = 1.0f;
        if (D_00148C2C->language == 4)
            scale = 0.9f;
        func_08C530(&D_00240188[slot], scale, scale);
    }
    if (D_00151428[slot]) {
        DrawSprite(D_00151640[slot], D_00240188[slot].left + 1, func_088F78((char *)&D_00240188[slot]));
        DrawSprite(D_00151648[slot], D_00240188[slot].right - 1, func_088F78((char *)&D_00240188[slot]));
        if (D_00151658[slot]) {
            D_00151658[slot] = 0;
            D_00151660[slot] = 1;
            func_096530(10);
        }
    }
}
