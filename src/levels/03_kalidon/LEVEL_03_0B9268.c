/* RAC5 role
 * Symbol: func_0B9268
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
 * Evidence: LEVEL_01_0B9200 lays out the same panels D_003437C8 and picks
 *   the two sprite numbers in D_00215040 and D_00215048, and LEVEL_01_0B8E68
 *   counts down the timers in D_00214E28. func_0AB280 draws a text panel,
 *   func_0AF180 a sprite and func_0B5E08 plays a sound by index. What the mark
 *   in D_00215060 is used for is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0B9268; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0B9268 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
    char pad_10[0x54 - 0x10];
} Panel;

extern unsigned int D_00214E28[];
extern unsigned char D_00214E30[];
extern int D_00215040[];
extern int D_00215048[];
extern unsigned char D_00215058[];
extern unsigned char D_00215060[];
extern Panel D_003437C8[];

extern float *func_0B4C50(int index);
extern void func_0A8C00(int mode, float *offset);
extern void func_0AB280(Panel *panel);
extern int func_0A8430(char *record);
extern void func_0AF180(unsigned int item, unsigned char mode, int x, int y, float scale_x, float scale_y, float angle, unsigned int color, float amount);
extern int func_0B5E08(int index);

static __inline__ void DrawSprite(int item, int x, int y)
{
    func_0AF180(item, 1, x, y, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0B9268(int slot)
{
    func_0A8C00(slot, func_0B4C50(4));
    if ((!D_00214E30[slot] && D_00214E28[slot]) || (D_00214E30[slot] && (D_00214E28[slot] & 8)))
        func_0AB280(&D_003437C8[slot]);
    if (D_00214E28[slot]) {
        DrawSprite(D_00215040[slot], D_003437C8[slot].left + 1, func_0A8430((char *)&D_003437C8[slot]));
        DrawSprite(D_00215048[slot], D_003437C8[slot].right - 1, func_0A8430((char *)&D_003437C8[slot]));
        if (D_00215058[slot]) {
            D_00215058[slot] = 0;
            D_00215060[slot] = 1;
            func_0B5E08(10);
        }
    }
}
