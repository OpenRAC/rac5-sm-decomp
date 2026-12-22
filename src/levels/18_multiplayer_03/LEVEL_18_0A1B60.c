/* RAC5 role
 * Symbol: func_0A1B60
 * Name: DrawHelpTextBox
 * Kind: inferred
 * Subsystem: HUD / Help text
 * Confidence: medium
 * Behavior: Draws the box of one help text slot. It returns when the slot
 *   has no opacity or its fade state is -1. It sets the draw color with an
 *   alpha from the opacity, narrows the box by the current width and height
 *   scale of the fade record, draws the box and one edge sprite on each side,
 *   and then restores the stored box.
 * Evidence: D_002761D0 and D_002766E0 are the text and fade records that
 *   LEVEL_01:0x0B39F8 fills when it shows a help text. func_095D20 and
 *   func_095D80 return the center and the width of a box, and func_09CB00
 *   receives a sprite number and a position. What the sprite numbers in
 *   D_001AB7A8 and D_001AB7B0 show is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0A1B60; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0A1B60 */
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

extern int D_001AB780[];
extern u32 D_001AB788[];
extern float D_001AB7A0[];
extern int D_001AB7A8[];
extern int D_001AB7B0[];
extern u32 D_001AB7D0[];
extern u32 D_001AB7D8[];
extern Text D_002761D0[];
extern Box D_00276278[];
extern Box D_002762B8[];
extern Fade D_002766E0[];

extern int func_0A2D40(int);
extern void func_096550(int, int);
extern int func_0A0BA8(void);
extern void func_096718(void);
extern void func_096B00(void);
extern void func_096370(u32);
extern int func_095D20(Box *);
extern int func_095D80(Box *);
extern int func_095D50(Box *);
extern void func_099368(Box *, float, float);
extern void func_09CB00(int, int, int, int, float, float, u32, float, float);
extern void func_096738(void);

static inline void DrawSprite(int sprite, int align, int x, int y, float scale_x, float scale_y, u32 color, float skew_x, float skew_y)
{
    func_09CB00(sprite, align, x, y, scale_x, scale_y, color, skew_x, skew_y);
}

void func_0A1B60(int slot)
{
    Box saved;
    int offset;
    int half;

    func_096550(slot, func_0A2D40(5));
    if (D_001AB780[slot] == 0)
        return;
    if (D_002766E0[slot].state == -1)
        return;
    offset = func_0A0BA8();
    func_096718();
    func_096B00();
    func_096370((D_001AB788[slot] & 0xFFFFFF) | ((D_001AB780[slot] * 2 - 1) << 24));
    saved = D_002761D0[slot].box;
    half = (int)(D_001AB7D8[slot] * (1.0f - D_002766E0[slot].height)) >> 1;
    D_002761D0[slot].box.bottom += offset - half;
    D_002761D0[slot].box.top += offset + half;
    if (D_001AB7D0[slot] == 0) {
        D_002761D0[slot].box.left = func_095D20(&D_002762B8[slot]) - (func_095D80(&D_002762B8[slot]) >> 1) * D_002766E0[slot].width;
        D_002761D0[slot].box.right = func_095D20(&D_002762B8[slot]) + (func_095D80(&D_002762B8[slot]) >> 1) * D_002766E0[slot].width;
        func_099368(&D_002761D0[slot].box, D_001AB7A0[slot], D_001AB7A0[slot]);
        DrawSprite(D_001AB7A8[slot], 1, D_002761D0[slot].box.left, func_095D50(&D_00276278[slot]) + offset, 1.0f, D_002766E0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_001AB7B0[slot], 1, D_002761D0[slot].box.right - 1, func_095D50(&D_00276278[slot]) + offset, 1.0f, D_002766E0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    } else {
        int center;
        int half_width;

        center = (short)func_095D20(&D_002762B8[slot]);
        half_width = ((D_001AB7D0[slot] >> 1) + 4) * D_002766E0[slot].width;
        D_002761D0[slot].box.left = center - half_width;
        D_002761D0[slot].box.right = center + half_width;
        func_099368(&D_002761D0[slot].box, D_001AB7A0[slot], D_001AB7A0[slot]);
        DrawSprite(D_001AB7A8[slot], 1, D_002761D0[slot].box.left, func_095D50(&D_002762B8[slot]) + offset, 1.0f, D_002766E0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_001AB7B0[slot], 1, D_002761D0[slot].box.right - 1, func_095D50(&D_002762B8[slot]) + offset, 1.0f, D_002766E0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    }
    func_096738();
    D_002761D0[slot].box = saved;
}
