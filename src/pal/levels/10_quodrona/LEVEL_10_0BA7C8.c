/* RAC5 role
 * Symbol: func_0BA7C8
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
 * Evidence: LEVEL_01_0B9200 lays out the same panels D_00331D48 and picks
 *   the two sprite numbers in D_002059C0 and D_002059C8, and LEVEL_01_0B8E68
 *   counts down the timers in D_002057A8. func_0AC618 draws a text panel,
 *   func_0B0518 a sprite and func_0B71F8 plays a sound by index. What the mark
 *   in D_002059E0 is used for is not known.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0BB480
 */

/* LEVEL_10.REL:0x0BB480 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
    char pad_10[0x54 - 0x10];
} Panel;

extern unsigned int D_002057A8[];
extern unsigned char D_002057B0[];
extern int D_002059C0[];
extern int D_002059C8[];
extern unsigned char D_002059D8[];
extern unsigned char D_002059E0[];
extern Panel D_00331D48[];

extern float *func_0B6040(int index);
extern void func_0A9F98(int mode, float *offset);
typedef struct {
    char pad[0x3C];
    int language;
} Settings;
extern Settings *D_001FCFAC;
extern void func_0ACD80(Panel *panel, float sx, float sy);
extern int func_0A97C8(char *record);
extern void func_0B0518(unsigned int item, unsigned char mode, int x, int y, float scale_x, float scale_y, float angle, unsigned int color, float amount);
extern int func_0B71F8(int index);

static __inline__ void DrawSprite(int item, int x, int y)
{
    func_0B0518(item, 1, x, y, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0BA7C8(int slot)
{
    func_0A9F98(slot, func_0B6040(4));
    if ((!D_002057B0[slot] && D_002057A8[slot]) || (D_002057B0[slot] && (D_002057A8[slot] & 8)))
    {
        float scale = 1.0f;
        if (D_001FCFAC->language == 4)
            scale = 0.9f;
        func_0ACD80(&D_00331D48[slot], scale, scale);
    }
    if (D_002057A8[slot]) {
        DrawSprite(D_002059C0[slot], D_00331D48[slot].left + 1, func_0A97C8((char *)&D_00331D48[slot]));
        DrawSprite(D_002059C8[slot], D_00331D48[slot].right - 1, func_0A97C8((char *)&D_00331D48[slot]));
        if (D_002059D8[slot]) {
            D_002059D8[slot] = 0;
            D_002059E0[slot] = 1;
            func_0B71F8(10);
        }
    }
}
