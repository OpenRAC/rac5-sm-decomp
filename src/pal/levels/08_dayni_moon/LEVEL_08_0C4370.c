/* RAC5 role
 * Symbol: func_0C4370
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
 * Evidence: LEVEL_01_0B9200 lays out the same panels D_00377BC8 and picks
 *   the two sprite numbers in D_00245880 and D_00245888, and LEVEL_01_0B8E68
 *   counts down the timers in D_00245668. func_0B5E38 draws a text panel,
 *   func_0B9D38 a sprite and func_0C0F10 plays a sound by index. What the mark
 *   in D_002458A0 is used for is not known.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0C5028
 */

/* LEVEL_08.REL:0x0C5028 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
    char pad_10[0x54 - 0x10];
} Panel;

extern unsigned int D_00245668[];
extern unsigned char D_00245670[];
extern int D_00245880[];
extern int D_00245888[];
extern unsigned char D_00245898[];
extern unsigned char D_002458A0[];
extern Panel D_00377BC8[];

extern float *func_0BFC40(int index);
extern void func_0B37B8(int mode, float *offset);
typedef struct {
    char pad[0x3C];
    int language;
} Settings;
extern Settings *D_0023CB2C;
extern void func_0B65A0(Panel *panel, float sx, float sy);
extern int func_0B2FA8(char *record);
extern void func_0B9D38(unsigned int item, unsigned char mode, int x, int y, float scale_x, float scale_y, float angle, unsigned int color, float amount);
extern int func_0C0F10(int index);

static __inline__ void DrawSprite(int item, int x, int y)
{
    func_0B9D38(item, 1, x, y, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

void func_0C4370(int slot)
{
    func_0B37B8(slot, func_0BFC40(4));
    if ((!D_00245670[slot] && D_00245668[slot]) || (D_00245670[slot] && (D_00245668[slot] & 8)))
    {
        float scale = 1.0f;
        if (D_0023CB2C->language == 4)
            scale = 0.9f;
        func_0B65A0(&D_00377BC8[slot], scale, scale);
    }
    if (D_00245668[slot]) {
        DrawSprite(D_00245880[slot], D_00377BC8[slot].left + 1, func_0B2FA8((char *)&D_00377BC8[slot]));
        DrawSprite(D_00245888[slot], D_00377BC8[slot].right - 1, func_0B2FA8((char *)&D_00377BC8[slot]));
        if (D_00245898[slot]) {
            D_00245898[slot] = 0;
            D_002458A0[slot] = 1;
            func_0C0F10(10);
        }
    }
}
