/* RAC5 role
 * Symbol: func_0A7928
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
 * Evidence: LEVEL_01_0B9200 lays out the same panels D_0027E508 and picks
 *   the two sprite numbers in D_0015BD40 and D_0015BD48, and LEVEL_01_0B8E68
 *   counts down the timers in D_0015BB28. func_099B10 draws a text panel,
 *   func_09DA10 a sprite and func_0A4570 plays a sound by index. What the mark
 *   in D_0015BD60 is used for is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0A7928; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0A7928 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
    char pad_10[0x54 - 0x10];
} Panel;

extern unsigned int D_0015BB28[];
extern unsigned char D_0015BB30[];
extern int D_0015BD40[];
extern int D_0015BD48[];
extern unsigned char D_0015BD58[];
extern unsigned char D_0015BD60[];
extern Panel D_0027E508[];

extern float *func_0A3460(int index);
extern void func_097490(int mode, float *offset);
extern void func_099B10(Panel *panel);
extern int func_096CC0(char *record);
extern void func_09DA10(unsigned int item, unsigned char mode, int x, int y, float scale_x, float scale_y, float angle, unsigned int color, float amount);
extern int func_0A4570(int index);

static __inline__ void DrawSprite(int item, int x, int y)
{
    func_09DA10(item, 1, x, y, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0A7928(int slot)
{
    func_097490(slot, func_0A3460(4));
    if ((!D_0015BB30[slot] && D_0015BB28[slot]) || (D_0015BB30[slot] && (D_0015BB28[slot] & 8)))
        func_099B10(&D_0027E508[slot]);
    if (D_0015BB28[slot]) {
        DrawSprite(D_0015BD40[slot], D_0027E508[slot].left + 1, func_096CC0((char *)&D_0027E508[slot]));
        DrawSprite(D_0015BD48[slot], D_0027E508[slot].right - 1, func_096CC0((char *)&D_0027E508[slot]));
        if (D_0015BD58[slot]) {
            D_0015BD58[slot] = 0;
            D_0015BD60[slot] = 1;
            func_0A4570(10);
        }
    }
}
