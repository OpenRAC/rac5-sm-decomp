/* RAC5 role
 * Symbol: func_0B9480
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
 *   Language 4 uses a scale of 0.9 on both axes.
 * Evidence: LEVEL_01_0B9200 lays out the same panels D_00328948 and picks
 *   the two sprite numbers in D_001FC9C0 and D_001FC9C8, and LEVEL_01_0B8E68
 *   counts down the timers in D_001FC7A8. func_0ABC68 draws a text panel,
 *   func_0AF400 a sprite and func_0B6020 plays a sound by index. What the mark
 *   in D_001FC9E0 is used for is not known.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0BA138
 */

/* LEVEL_01.REL:0x0BA138 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
    char pad_10[0x54 - 0x10];
} Panel;

extern unsigned int D_001FC7A8[];
extern unsigned char D_001FC7B0[];
extern int D_001FC9C0[];
extern int D_001FC9C8[];
extern unsigned char D_001FC9D8[];
extern unsigned char D_001FC9E0[];
extern Panel D_00328948[];

extern float *func_0B4E68(int index);
extern void func_0A8E80(int mode, float *offset);
typedef struct {
    char pad[0x3C];
    int language;
} Settings;
extern Settings *D_001F3FAC;
extern void func_0ABC68(Panel *panel, float sx, float sy);
extern int func_0A86B0(char *record);
extern void func_0AF400(unsigned int item, unsigned char mode, int x, int y, float scale_x, float scale_y, float angle, unsigned int color, float amount);
extern int func_0B6020(int index);

static __inline__ void DrawSprite(int item, int x, int y)
{
    func_0AF400(item, 1, x, y, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0B9480(int slot)
{
    func_0A8E80(slot, func_0B4E68(4));
    if ((!D_001FC7B0[slot] && D_001FC7A8[slot]) || (D_001FC7B0[slot] && (D_001FC7A8[slot] & 8)))
    {
        float scale = 1.0f;
        if (D_001F3FAC->language == 4)
            scale = 0.9f;
        func_0ABC68(&D_00328948[slot], scale, scale);
    }
    if (D_001FC7A8[slot]) {
        DrawSprite(D_001FC9C0[slot], D_00328948[slot].left + 1, func_0A86B0((char *)&D_00328948[slot]));
        DrawSprite(D_001FC9C8[slot], D_00328948[slot].right - 1, func_0A86B0((char *)&D_00328948[slot]));
        if (D_001FC9D8[slot]) {
            D_001FC9D8[slot] = 0;
            D_001FC9E0[slot] = 1;
            func_0B6020(10);
        }
    }
}
