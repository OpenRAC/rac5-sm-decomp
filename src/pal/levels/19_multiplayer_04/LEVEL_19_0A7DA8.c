/* RAC5 role
 * Symbol: func_0A7DA8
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
 * Evidence: LEVEL_01_0B9200 lays out the same panels D_00276A08 and picks
 *   the two sprite numbers in D_001ABBC0 and D_001ABBC8, and LEVEL_01_0B8E68
 *   counts down the timers in D_001AB9A8. func_099480 draws a text panel,
 *   func_09D380 a sprite and func_0A4928 plays a sound by index. What the mark
 *   in D_001ABBE0 is used for is not known.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0A89F8
 */

/* LEVEL_19.REL:0x0A89F8 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
    char pad_10[0x54 - 0x10];
} Panel;

extern unsigned int D_001AB9A8[];
extern unsigned char D_001AB9B0[];
extern int D_001ABBC0[];
extern int D_001ABBC8[];
extern unsigned char D_001ABBD8[];
extern unsigned char D_001ABBE0[];
extern Panel D_00276A08[];

extern float *func_0A35C0(int index);
extern void func_096DD0(int mode, float *offset);
typedef struct {
    char pad[0x3C];
    int language;
} Settings;
extern Settings *D_001A2C34;
extern void func_099BE8(Panel *panel, float sx, float sy);
extern int func_0965D0(char *record);
extern void func_09D380(unsigned int item, unsigned char mode, int x, int y, float scale_x, float scale_y, float angle, unsigned int color, float amount);
extern int func_0A4928(int index);

static __inline__ void DrawSprite(int item, int x, int y)
{
    func_09D380(item, 1, x, y, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0A7DA8(int slot)
{
    func_096DD0(slot, func_0A35C0(4));
    if ((!D_001AB9B0[slot] && D_001AB9A8[slot]) || (D_001AB9B0[slot] && (D_001AB9A8[slot] & 8)))
    {
        float scale = 1.0f;
        if (D_001A2C34->language == 4)
            scale = 0.9f;
        func_099BE8(&D_00276A08[slot], scale, scale);
    }
    if (D_001AB9A8[slot]) {
        DrawSprite(D_001ABBC0[slot], D_00276A08[slot].left + 1, func_0965D0((char *)&D_00276A08[slot]));
        DrawSprite(D_001ABBC8[slot], D_00276A08[slot].right - 1, func_0965D0((char *)&D_00276A08[slot]));
        if (D_001ABBD8[slot]) {
            D_001ABBD8[slot] = 0;
            D_001ABBE0[slot] = 1;
            func_0A4928(10);
        }
    }
}
