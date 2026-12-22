/* RAC5 role
 * Symbol: func_0B2990
 * Name: DrawHelpTextBox
 * Kind: inferred
 * Subsystem: HUD / Help text
 * Confidence: medium
 * Behavior: Draws the box of one help text slot. It returns when the slot
 *   has no opacity or its fade state is -1. It sets the draw color with an
 *   alpha from the opacity, narrows the box by the current width and height
 *   scale of the fade record, draws the box and one edge sprite on each side,
 *   and then restores the stored box.
 * Evidence: D_00313A10 and D_00313B20 are the text and fade records that
 *   LEVEL_01:0x0B39F8 fills when it shows a help text. func_0A6C40 and
 *   func_0A6CA0 return the center and the width of a box, and func_0AD9C0
 *   receives a sprite number and a position. What the sprite numbers in
 *   D_001EB668 and D_001EB670 show is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0B2990; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0B2990 */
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

extern int D_001EB640[];
extern u32 D_001EB648[];
extern float D_001EB660[];
extern int D_001EB668[];
extern int D_001EB670[];
extern u32 D_001EB690[];
extern u32 D_001EB698[];
extern Text D_00313A10[];
extern Box D_00313AB8[];
extern Box D_00313AF8[];
extern Fade D_00313B20[];

extern int func_0B3428(int);
extern void func_0A7440(int, int);
extern int func_0B17F0(void);
extern void func_0A75D8(void);
extern void func_0A79C0(void);
extern void func_0A7260(u32);
extern int func_0A6C40(Box *);
extern int func_0A6CA0(Box *);
extern int func_0A6C70(Box *);
extern void func_0AA228(Box *, float, float);
extern void func_0AD9C0(int, int, int, int, float, float, u32, float, float);
extern void func_0A75F8(void);

static inline void DrawSprite(int sprite, int align, int x, int y, float scale_x, float scale_y, u32 color, float skew_x, float skew_y)
{
    func_0AD9C0(sprite, align, x, y, scale_x, scale_y, color, skew_x, skew_y);
}

void func_0B2990(int slot)
{
    Box saved;
    int offset;
    int half;

    func_0A7440(slot, func_0B3428(5));
    if (D_001EB640[slot] == 0)
        return;
    if (D_00313B20[slot].state == -1)
        return;
    offset = func_0B17F0();
    func_0A75D8();
    func_0A79C0();
    func_0A7260((D_001EB648[slot] & 0xFFFFFF) | ((D_001EB640[slot] * 2 - 1) << 24));
    saved = D_00313A10[slot].box;
    half = (int)(D_001EB698[slot] * (1.0f - D_00313B20[slot].height)) >> 1;
    D_00313A10[slot].box.bottom += offset - half;
    D_00313A10[slot].box.top += offset + half;
    if (D_001EB690[slot] == 0) {
        D_00313A10[slot].box.left = func_0A6C40(&D_00313AF8[slot]) - (func_0A6CA0(&D_00313AF8[slot]) >> 1) * D_00313B20[slot].width;
        D_00313A10[slot].box.right = func_0A6C40(&D_00313AF8[slot]) + (func_0A6CA0(&D_00313AF8[slot]) >> 1) * D_00313B20[slot].width;
        func_0AA228(&D_00313A10[slot].box, D_001EB660[slot], D_001EB660[slot]);
        DrawSprite(D_001EB668[slot], 1, D_00313A10[slot].box.left, func_0A6C70(&D_00313AB8[slot]) + offset, 1.0f, D_00313B20[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_001EB670[slot], 1, D_00313A10[slot].box.right - 1, func_0A6C70(&D_00313AB8[slot]) + offset, 1.0f, D_00313B20[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    } else {
        int center;
        int half_width;

        center = (short)func_0A6C40(&D_00313AF8[slot]);
        half_width = ((D_001EB690[slot] >> 1) + 4) * D_00313B20[slot].width;
        D_00313A10[slot].box.left = center - half_width;
        D_00313A10[slot].box.right = center + half_width;
        func_0AA228(&D_00313A10[slot].box, D_001EB660[slot], D_001EB660[slot]);
        DrawSprite(D_001EB668[slot], 1, D_00313A10[slot].box.left, func_0A6C70(&D_00313AF8[slot]) + offset, 1.0f, D_00313B20[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_001EB670[slot], 1, D_00313A10[slot].box.right - 1, func_0A6C70(&D_00313AF8[slot]) + offset, 1.0f, D_00313B20[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    }
    func_0A75F8();
    D_00313A10[slot].box = saved;
}
