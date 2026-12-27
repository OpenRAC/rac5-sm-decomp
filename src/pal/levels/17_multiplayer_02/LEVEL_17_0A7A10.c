/* RAC5 role
 * Symbol: func_0A7A10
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
 * Evidence: LEVEL_01_0B9200 lays out the same panels D_00267B88 and picks
 *   the two sprite numbers in D_0019E040 and D_0019E048, and LEVEL_01_0B8E68
 *   counts down the timers in D_0019DE28. func_0990E8 draws a text panel,
 *   func_09CFE8 a sprite and func_0A4590 plays a sound by index. What the mark
 *   in D_0019E060 is used for is not known.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0A8660
 */

/* LEVEL_17.REL:0x0A8660 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
    char pad_10[0x54 - 0x10];
} Panel;

extern unsigned int D_0019DE28[];
extern unsigned char D_0019DE30[];
extern int D_0019E040[];
extern int D_0019E048[];
extern unsigned char D_0019E058[];
extern unsigned char D_0019E060[];
extern Panel D_00267B88[];

extern float *func_0A3228(int index);
extern void func_096A38(int mode, float *offset);
typedef struct {
    char pad[0x3C];
    int language;
} Settings;
extern Settings *D_001950B4;
extern void func_099850(Panel *panel, float sx, float sy);
extern int func_096238(char *record);
extern void func_09CFE8(unsigned int item, unsigned char mode, int x, int y, float scale_x, float scale_y, float angle, unsigned int color, float amount);
extern int func_0A4590(int index);

static __inline__ void DrawSprite(int item, int x, int y)
{
    func_09CFE8(item, 1, x, y, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0A7A10(int slot)
{
    func_096A38(slot, func_0A3228(4));
    if ((!D_0019DE30[slot] && D_0019DE28[slot]) || (D_0019DE30[slot] && (D_0019DE28[slot] & 8)))
    {
        float scale = 1.0f;
        if (D_001950B4->language == 4)
            scale = 0.9f;
        func_099850(&D_00267B88[slot], scale, scale);
    }
    if (D_0019DE28[slot]) {
        DrawSprite(D_0019E040[slot], D_00267B88[slot].left + 1, func_096238((char *)&D_00267B88[slot]));
        DrawSprite(D_0019E048[slot], D_00267B88[slot].right - 1, func_096238((char *)&D_00267B88[slot]));
        if (D_0019E058[slot]) {
            D_0019E058[slot] = 0;
            D_0019E060[slot] = 1;
            func_0A4590(10);
        }
    }
}
