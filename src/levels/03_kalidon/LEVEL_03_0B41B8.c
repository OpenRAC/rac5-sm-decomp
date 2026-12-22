/* RAC5 role
 * Symbol: func_0B41B8
 * Name: DrawHelpTextBox
 * Kind: inferred
 * Subsystem: HUD / Help text
 * Confidence: medium
 * Behavior: Draws the box of one help text slot. It returns when the slot
 *   has no opacity or its fade state is -1. It sets the draw color with an
 *   alpha from the opacity, narrows the box by the current width and height
 *   scale of the fade record, draws the box and one edge sprite on each side,
 *   and then restores the stored box.
 * Evidence: D_003429D0 and D_00342AE0 are the text and fade records that
 *   LEVEL_01:0x0B39F8 fills when it shows a help text. func_0A8400 and
 *   func_0A8460 return the center and the width of a box, and func_0AF180
 *   receives a sprite number and a position. What the sprite numbers in
 *   D_00214968 and D_00214970 show is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0B41B8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0B41B8 */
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

extern int D_00214940[];
extern u32 D_00214948[];
extern float D_00214960[];
extern int D_00214968[];
extern int D_00214970[];
extern u32 D_00214990[];
extern u32 D_00214998[];
extern Text D_003429D0[];
extern Box D_00342A78[];
extern Box D_00342AB8[];
extern Fade D_00342AE0[];

extern int func_0B4C50(int);
extern void func_0A8C00(int, int);
extern int func_0B3018(void);
extern void func_0A8D98(void);
extern void func_0A9180(void);
extern void func_0A8A20(u32);
extern int func_0A8400(Box *);
extern int func_0A8460(Box *);
extern int func_0A8430(Box *);
extern void func_0AB9E8(Box *, float, float);
extern void func_0AF180(int, int, int, int, float, float, u32, float, float);
extern void func_0A8DB8(void);

static inline void DrawSprite(int sprite, int align, int x, int y, float scale_x, float scale_y, u32 color, float skew_x, float skew_y)
{
    func_0AF180(sprite, align, x, y, scale_x, scale_y, color, skew_x, skew_y);
}

void func_0B41B8(int slot)
{
    Box saved;
    int offset;
    int half;

    func_0A8C00(slot, func_0B4C50(5));
    if (D_00214940[slot] == 0)
        return;
    if (D_00342AE0[slot].state == -1)
        return;
    offset = func_0B3018();
    func_0A8D98();
    func_0A9180();
    func_0A8A20((D_00214948[slot] & 0xFFFFFF) | ((D_00214940[slot] * 2 - 1) << 24));
    saved = D_003429D0[slot].box;
    half = (int)(D_00214998[slot] * (1.0f - D_00342AE0[slot].height)) >> 1;
    D_003429D0[slot].box.bottom += offset - half;
    D_003429D0[slot].box.top += offset + half;
    if (D_00214990[slot] == 0) {
        D_003429D0[slot].box.left = func_0A8400(&D_00342AB8[slot]) - (func_0A8460(&D_00342AB8[slot]) >> 1) * D_00342AE0[slot].width;
        D_003429D0[slot].box.right = func_0A8400(&D_00342AB8[slot]) + (func_0A8460(&D_00342AB8[slot]) >> 1) * D_00342AE0[slot].width;
        func_0AB9E8(&D_003429D0[slot].box, D_00214960[slot], D_00214960[slot]);
        DrawSprite(D_00214968[slot], 1, D_003429D0[slot].box.left, func_0A8430(&D_00342A78[slot]) + offset, 1.0f, D_00342AE0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_00214970[slot], 1, D_003429D0[slot].box.right - 1, func_0A8430(&D_00342A78[slot]) + offset, 1.0f, D_00342AE0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    } else {
        int center;
        int half_width;

        center = (short)func_0A8400(&D_00342AB8[slot]);
        half_width = ((D_00214990[slot] >> 1) + 4) * D_00342AE0[slot].width;
        D_003429D0[slot].box.left = center - half_width;
        D_003429D0[slot].box.right = center + half_width;
        func_0AB9E8(&D_003429D0[slot].box, D_00214960[slot], D_00214960[slot]);
        DrawSprite(D_00214968[slot], 1, D_003429D0[slot].box.left, func_0A8430(&D_00342AB8[slot]) + offset, 1.0f, D_00342AE0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_00214970[slot], 1, D_003429D0[slot].box.right - 1, func_0A8430(&D_00342AB8[slot]) + offset, 1.0f, D_00342AE0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    }
    func_0A8DB8();
    D_003429D0[slot].box = saved;
}
