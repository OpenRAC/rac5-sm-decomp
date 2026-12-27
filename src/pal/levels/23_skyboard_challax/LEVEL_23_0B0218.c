/* RAC5 role
 * Symbol: func_0B0218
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
 * Evidence: LEVEL_01_0B9200 lays out the same panels D_002F9D88 and picks
 *   the two sprite numbers in D_001CFDC0 and D_001CFDC8, and LEVEL_01_0B8E68
 *   counts down the timers in D_001CFBA8. func_0A2270 draws a text panel,
 *   func_0A6170 a sprite and func_0ACDE8 plays a sound by index. What the mark
 *   in D_001CFDE0 is used for is not known.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0B0E60
 */

/* LEVEL_23.REL:0x0B0E60 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
    char pad_10[0x54 - 0x10];
} Panel;

extern unsigned int D_001CFBA8[];
extern unsigned char D_001CFBB0[];
extern int D_001CFDC0[];
extern int D_001CFDC8[];
extern unsigned char D_001CFDD8[];
extern unsigned char D_001CFDE0[];
extern Panel D_002F9D88[];

extern float *func_0ABC48(int index);
extern void func_09FBF0(int mode, float *offset);
typedef struct {
    char pad[0x3C];
    int language;
} Settings;
extern Settings *D_001C73AC;
extern void func_0A29D8(Panel *panel, float sx, float sy);
extern int func_09F420(char *record);
extern void func_0A6170(unsigned int item, unsigned char mode, int x, int y, float scale_x, float scale_y, float angle, unsigned int color, float amount);
extern int func_0ACDE8(int index);

static __inline__ void DrawSprite(int item, int x, int y)
{
    func_0A6170(item, 1, x, y, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0B0218(int slot)
{
    func_09FBF0(slot, func_0ABC48(4));
    if ((!D_001CFBB0[slot] && D_001CFBA8[slot]) || (D_001CFBB0[slot] && (D_001CFBA8[slot] & 8)))
    {
        float scale = 1.0f;
        if (D_001C73AC->language == 4)
            scale = 0.9f;
        func_0A29D8(&D_002F9D88[slot], scale, scale);
    }
    if (D_001CFBA8[slot]) {
        DrawSprite(D_001CFDC0[slot], D_002F9D88[slot].left + 1, func_09F420((char *)&D_002F9D88[slot]));
        DrawSprite(D_001CFDC8[slot], D_002F9D88[slot].right - 1, func_09F420((char *)&D_002F9D88[slot]));
        if (D_001CFDD8[slot]) {
            D_001CFDD8[slot] = 0;
            D_001CFDE0[slot] = 1;
            func_0ACDE8(10);
        }
    }
}
