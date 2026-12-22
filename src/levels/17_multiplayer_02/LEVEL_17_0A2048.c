/* RAC5 role
 * Symbol: func_0A2048
 * Name: DrawHelpTextBox
 * Kind: inferred
 * Subsystem: HUD / Help text
 * Confidence: medium
 * Behavior: Draws the box of one help text slot. It returns when the slot
 *   has no opacity or its fade state is -1. It sets the draw color with an
 *   alpha from the opacity, narrows the box by the current width and height
 *   scale of the fade record, draws the box and one edge sprite on each side,
 *   and then restores the stored box.
 * Evidence: D_00267150 and D_00267660 are the text and fade records that
 *   LEVEL_01:0x0B39F8 fills when it shows a help text. func_096208 and
 *   func_096268 return the center and the width of a box, and func_09CFE8
 *   receives a sprite number and a position. What the sprite numbers in
 *   D_0019D928 and D_0019D930 show is not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0A2048; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0A2048 */
typedef unsigned int u32;

typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Box;

typedef struct {
    Box box;
    char pad10[0x54 - 0x10];
} Text;

typedef struct {
    int time;
    float width;
    float height;
    signed char state;
    char pad0D[3];
} Fade;

extern int D_0019D900[];
extern u32 D_0019D908[];
extern float D_0019D920[];
extern int D_0019D928[];
extern int D_0019D930[];
extern u32 D_0019D950[];
extern u32 D_0019D958[];
extern Text D_00267150[];
extern Box D_002671F8[];
extern Box D_00267238[];
extern Fade D_00267660[];

extern int func_0A3228(int);
extern void func_096A38(int, int);
extern int func_0A1090(void);
extern void func_096C00(void);
extern void func_096FE8(void);
extern void func_096858(u32);
extern int func_096208(Box *);
extern int func_096268(Box *);
extern int func_096238(Box *);
extern void func_099850(Box *, float, float);
extern void func_09CFE8(int, int, int, int, float, float, u32, float, float);
extern void func_096C20(void);

static inline void DrawSprite(int sprite, int align, int x, int y, float scale_x, float scale_y, u32 color, float skew_x, float skew_y)
{
    func_09CFE8(sprite, align, x, y, scale_x, scale_y, color, skew_x, skew_y);
}

void func_0A2048(int slot)
{
    Box saved;
    int offset;
    int half;

    func_096A38(slot, func_0A3228(5));
    if (D_0019D900[slot] == 0)
        return;
    if (D_00267660[slot].state == -1)
        return;
    offset = func_0A1090();
    func_096C00();
    func_096FE8();
    func_096858((D_0019D908[slot] & 0xFFFFFF) | ((D_0019D900[slot] * 2 - 1) << 24));
    saved = D_00267150[slot].box;
    half = (int)(D_0019D958[slot] * (1.0f - D_00267660[slot].height)) >> 1;
    D_00267150[slot].box.bottom += offset - half;
    D_00267150[slot].box.top += offset + half;
    if (D_0019D950[slot] == 0) {
        D_00267150[slot].box.left = func_096208(&D_00267238[slot]) - (func_096268(&D_00267238[slot]) >> 1) * D_00267660[slot].width;
        D_00267150[slot].box.right = func_096208(&D_00267238[slot]) + (func_096268(&D_00267238[slot]) >> 1) * D_00267660[slot].width;
        func_099850(&D_00267150[slot].box, D_0019D920[slot], D_0019D920[slot]);
        DrawSprite(D_0019D928[slot], 1, D_00267150[slot].box.left, func_096238(&D_002671F8[slot]) + offset, 1.0f, D_00267660[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_0019D930[slot], 1, D_00267150[slot].box.right - 1, func_096238(&D_002671F8[slot]) + offset, 1.0f, D_00267660[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    } else {
        int center;
        int half_width;

        center = (short)func_096208(&D_00267238[slot]);
        half_width = ((D_0019D950[slot] >> 1) + 4) * D_00267660[slot].width;
        D_00267150[slot].box.left = center - half_width;
        D_00267150[slot].box.right = center + half_width;
        func_099850(&D_00267150[slot].box, D_0019D920[slot], D_0019D920[slot]);
        DrawSprite(D_0019D928[slot], 1, D_00267150[slot].box.left, func_096238(&D_00267238[slot]) + offset, 1.0f, D_00267660[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_0019D930[slot], 1, D_00267150[slot].box.right - 1, func_096238(&D_00267238[slot]) + offset, 1.0f, D_00267660[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    }
    func_096C20();
    D_00267150[slot].box = saved;
}
