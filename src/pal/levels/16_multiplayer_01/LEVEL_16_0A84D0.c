/* RAC5 role
 * Symbol: func_0A84D0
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
 * Evidence: LEVEL_01_0B9200 lays out the same panels D_00276888 and picks
 *   the two sprite numbers in D_001AAA40 and D_001AAA48, and LEVEL_01_0B8E68
 *   counts down the timers in D_001AA828. func_099BF0 draws a text panel,
 *   func_09DAF0 a sprite and func_0A50B0 plays a sound by index. What the mark
 *   in D_001AAA60 is used for is not known.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0A9120
 */

/* LEVEL_16.REL:0x0A9120 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
    char pad_10[0x54 - 0x10];
} Panel;

extern unsigned int D_001AA828[];
extern unsigned char D_001AA830[];
extern int D_001AAA40[];
extern int D_001AAA48[];
extern unsigned char D_001AAA58[];
extern unsigned char D_001AAA60[];
extern Panel D_00276888[];

extern float *func_0A3D48(int index);
extern void func_097540(int mode, float *offset);
typedef struct {
    char pad[0x3C];
    int language;
} Settings;
extern Settings *D_001A1AB4;
extern void func_09A358(Panel *panel, float sx, float sy);
extern int func_096D40(char *record);
extern void func_09DAF0(unsigned int item, unsigned char mode, int x, int y, float scale_x, float scale_y, float angle, unsigned int color, float amount);
extern int func_0A50B0(int index);

static __inline__ void DrawSprite(int item, int x, int y)
{
    func_09DAF0(item, 1, x, y, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0A84D0(int slot)
{
    func_097540(slot, func_0A3D48(4));
    if ((!D_001AA830[slot] && D_001AA828[slot]) || (D_001AA830[slot] && (D_001AA828[slot] & 8)))
    {
        float scale = 1.0f;
        if (D_001A1AB4->language == 4)
            scale = 0.9f;
        func_09A358(&D_00276888[slot], scale, scale);
    }
    if (D_001AA828[slot]) {
        DrawSprite(D_001AAA40[slot], D_00276888[slot].left + 1, func_096D40((char *)&D_00276888[slot]));
        DrawSprite(D_001AAA48[slot], D_00276888[slot].right - 1, func_096D40((char *)&D_00276888[slot]));
        if (D_001AAA58[slot]) {
            D_001AAA58[slot] = 0;
            D_001AAA60[slot] = 1;
            func_0A50B0(10);
        }
    }
}
