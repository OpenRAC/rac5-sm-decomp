/* RAC5 role
 * Symbol: func_0B7A28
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
 * Evidence: LEVEL_01_0B9200 lays out the same panels D_00314808 and picks
 *   the two sprite numbers in D_001EBD40 and D_001EBD48, and LEVEL_01_0B8E68
 *   counts down the timers in D_001EBB28. func_0A9AC0 draws a text panel,
 *   func_0AD9C0 a sprite and func_0B45C8 plays a sound by index. What the mark
 *   in D_001EBD60 is used for is not known.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0B86D0
 */

/* LEVEL_05.REL:0x0B86D0 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
    char pad_10[0x54 - 0x10];
} Panel;

extern unsigned int D_001EBB28[];
extern unsigned char D_001EBB30[];
extern int D_001EBD40[];
extern int D_001EBD48[];
extern unsigned char D_001EBD58[];
extern unsigned char D_001EBD60[];
extern Panel D_00314808[];

extern float *func_0B3428(int index);
extern void func_0A7440(int mode, float *offset);
typedef struct {
    char pad[0x3C];
    int language;
} Settings;
extern Settings *D_001E332C;
extern void func_0AA228(Panel *panel, float sx, float sy);
extern int func_0A6C70(char *record);
extern void func_0AD9C0(unsigned int item, unsigned char mode, int x, int y, float scale_x, float scale_y, float angle, unsigned int color, float amount);
extern int func_0B45C8(int index);

static __inline__ void DrawSprite(int item, int x, int y)
{
    func_0AD9C0(item, 1, x, y, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0B7A28(int slot)
{
    func_0A7440(slot, func_0B3428(4));
    if ((!D_001EBB30[slot] && D_001EBB28[slot]) || (D_001EBB30[slot] && (D_001EBB28[slot] & 8)))
    {
        float scale = 1.0f;
        if (D_001E332C->language == 4)
            scale = 0.9f;
        func_0AA228(&D_00314808[slot], scale, scale);
    }
    if (D_001EBB28[slot]) {
        DrawSprite(D_001EBD40[slot], D_00314808[slot].left + 1, func_0A6C70((char *)&D_00314808[slot]));
        DrawSprite(D_001EBD48[slot], D_00314808[slot].right - 1, func_0A6C70((char *)&D_00314808[slot]));
        if (D_001EBD58[slot]) {
            D_001EBD58[slot] = 0;
            D_001EBD60[slot] = 1;
            func_0B45C8(10);
        }
    }
}
