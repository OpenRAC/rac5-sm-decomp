/* RAC5 role
 * Symbol: func_08D248
 * Name: DrawHelpTextBox
 * Kind: inferred
 * Subsystem: HUD / Help text
 * Confidence: medium
 * Behavior: Draws the box of one help text slot. It returns when the slot
 *   has no opacity or its fade state is -1. It sets the draw color with an
 *   alpha from the opacity, narrows the box by the current width and height
 *   scale of the fade record, draws the box and one edge sprite on each side,
 *   and then restores the stored box.
 * Evidence: D_00199690 and D_00199BA0 are the text and fade records that
 *   LEVEL_01:0x0B39F8 fills when it shows a help text. func_081408 and
 *   func_081468 return the center and the width of a box, and func_0881E8
 *   receives a sprite number and a position. What the sprite numbers in
 *   D_0010CA08 and D_0010CA10 show is not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x08D248; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x08D248 */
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

extern int D_0010C9E0[];
extern u32 D_0010C9E8[];
extern float D_0010CA00[];
extern int D_0010CA08[];
extern int D_0010CA10[];
extern u32 D_0010CA30[];
extern u32 D_0010CA38[];
extern Text D_00199690[];
extern Box D_00199738[];
extern Box D_00199778[];
extern Fade D_00199BA0[];

extern int func_08E3C0(int);
extern void func_081C38(int, int);
extern int func_08C290(void);
extern void func_081E00(void);
extern void func_0821E8(void);
extern void func_081A58(u32);
extern int func_081408(Box *);
extern int func_081468(Box *);
extern int func_081438(Box *);
extern void func_084A50(Box *, float, float);
extern void func_0881E8(int, int, int, int, float, float, u32, float, float);
extern void func_081E20(void);

static inline void DrawSprite(int sprite, int align, int x, int y, float scale_x, float scale_y, u32 color, float skew_x, float skew_y)
{
    func_0881E8(sprite, align, x, y, scale_x, scale_y, color, skew_x, skew_y);
}

void func_08D248(int slot)
{
    Box saved;
    int offset;
    int half;

    func_081C38(slot, func_08E3C0(5));
    if (D_0010C9E0[slot] == 0)
        return;
    if (D_00199BA0[slot].state == -1)
        return;
    offset = func_08C290();
    func_081E00();
    func_0821E8();
    func_081A58((D_0010C9E8[slot] & 0xFFFFFF) | ((D_0010C9E0[slot] * 2 - 1) << 24));
    saved = D_00199690[slot].box;
    half = (int)(D_0010CA38[slot] * (1.0f - D_00199BA0[slot].height)) >> 1;
    D_00199690[slot].box.bottom += offset - half;
    D_00199690[slot].box.top += offset + half;
    if (D_0010CA30[slot] == 0) {
        D_00199690[slot].box.left = func_081408(&D_00199778[slot]) - (func_081468(&D_00199778[slot]) >> 1) * D_00199BA0[slot].width;
        D_00199690[slot].box.right = func_081408(&D_00199778[slot]) + (func_081468(&D_00199778[slot]) >> 1) * D_00199BA0[slot].width;
        func_084A50(&D_00199690[slot].box, D_0010CA00[slot], D_0010CA00[slot]);
        DrawSprite(D_0010CA08[slot], 1, D_00199690[slot].box.left, func_081438(&D_00199738[slot]) + offset, 1.0f, D_00199BA0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_0010CA10[slot], 1, D_00199690[slot].box.right - 1, func_081438(&D_00199738[slot]) + offset, 1.0f, D_00199BA0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    } else {
        int center;
        int half_width;

        center = (short)func_081408(&D_00199778[slot]);
        half_width = ((D_0010CA30[slot] >> 1) + 4) * D_00199BA0[slot].width;
        D_00199690[slot].box.left = center - half_width;
        D_00199690[slot].box.right = center + half_width;
        func_084A50(&D_00199690[slot].box, D_0010CA00[slot], D_0010CA00[slot]);
        DrawSprite(D_0010CA08[slot], 1, D_00199690[slot].box.left, func_081438(&D_00199778[slot]) + offset, 1.0f, D_00199BA0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_0010CA10[slot], 1, D_00199690[slot].box.right - 1, func_081438(&D_00199778[slot]) + offset, 1.0f, D_00199BA0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    }
    func_081E20();
    D_00199690[slot].box = saved;
}
