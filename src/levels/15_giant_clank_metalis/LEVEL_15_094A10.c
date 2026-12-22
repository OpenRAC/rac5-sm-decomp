/* RAC5 role
 * Symbol: func_094A10
 * Name: DrawHelpTextBox
 * Kind: inferred
 * Subsystem: HUD / Help text
 * Confidence: medium
 * Behavior: Draws the box of one help text slot. It returns when the slot
 *   has no opacity or its fade state is -1. It sets the draw color with an
 *   alpha from the opacity, narrows the box by the current width and height
 *   scale of the fade record, draws the box and one edge sprite on each side,
 *   and then restores the stored box.
 * Evidence: D_0023FB90 and D_0023FCA0 are the text and fade records that
 *   LEVEL_01:0x0B39F8 fills when it shows a help text. func_088F48 and
 *   func_088FA8 return the center and the width of a box, and func_08FCC8
 *   receives a sprite number and a position. What the sprite numbers in
 *   D_00150F68 and D_00150F70 show is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x094A10, LEVEL_21.REL + 0x094A10; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x094A10 */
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

extern int D_00150F40[];
extern u32 D_00150F48[];
extern float D_00150F60[];
extern int D_00150F68[];
extern int D_00150F70[];
extern u32 D_00150F90[];
extern u32 D_00150F98[];
extern Text D_0023FB90[];
extern Box D_0023FC38[];
extern Box D_0023FC78[];
extern Fade D_0023FCA0[];

extern int func_095420(int);
extern void func_089748(int, int);
extern int func_093AF8(void);
extern void func_0898E0(void);
extern void func_089CC8(void);
extern void func_089568(u32);
extern int func_088F48(Box *);
extern int func_088FA8(Box *);
extern int func_088F78(Box *);
extern void func_08C530(Box *, float, float);
extern void func_08FCC8(int, int, int, int, float, float, u32, float, float);
extern void func_089900(void);

static inline void DrawSprite(int sprite, int align, int x, int y, float scale_x, float scale_y, u32 color, float skew_x, float skew_y)
{
    func_08FCC8(sprite, align, x, y, scale_x, scale_y, color, skew_x, skew_y);
}

void func_094A10(int slot)
{
    Box saved;
    int offset;
    int half;

    func_089748(slot, func_095420(5));
    if (D_00150F40[slot] == 0)
        return;
    if (D_0023FCA0[slot].state == -1)
        return;
    offset = func_093AF8();
    func_0898E0();
    func_089CC8();
    func_089568((D_00150F48[slot] & 0xFFFFFF) | ((D_00150F40[slot] * 2 - 1) << 24));
    saved = D_0023FB90[slot].box;
    half = (int)(D_00150F98[slot] * (1.0f - D_0023FCA0[slot].height)) >> 1;
    D_0023FB90[slot].box.bottom += offset - half;
    D_0023FB90[slot].box.top += offset + half;
    if (D_00150F90[slot] == 0) {
        D_0023FB90[slot].box.left = func_088F48(&D_0023FC78[slot]) - (func_088FA8(&D_0023FC78[slot]) >> 1) * D_0023FCA0[slot].width;
        D_0023FB90[slot].box.right = func_088F48(&D_0023FC78[slot]) + (func_088FA8(&D_0023FC78[slot]) >> 1) * D_0023FCA0[slot].width;
        func_08C530(&D_0023FB90[slot].box, D_00150F60[slot], D_00150F60[slot]);
        DrawSprite(D_00150F68[slot], 1, D_0023FB90[slot].box.left, func_088F78(&D_0023FC38[slot]) + offset, 1.0f, D_0023FCA0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_00150F70[slot], 1, D_0023FB90[slot].box.right - 1, func_088F78(&D_0023FC38[slot]) + offset, 1.0f, D_0023FCA0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    } else {
        int center;
        int half_width;

        center = (short)func_088F48(&D_0023FC78[slot]);
        half_width = ((D_00150F90[slot] >> 1) + 4) * D_0023FCA0[slot].width;
        D_0023FB90[slot].box.left = center - half_width;
        D_0023FB90[slot].box.right = center + half_width;
        func_08C530(&D_0023FB90[slot].box, D_00150F60[slot], D_00150F60[slot]);
        DrawSprite(D_00150F68[slot], 1, D_0023FB90[slot].box.left, func_088F78(&D_0023FC78[slot]) + offset, 1.0f, D_0023FCA0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_00150F70[slot], 1, D_0023FB90[slot].box.right - 1, func_088F78(&D_0023FC78[slot]) + offset, 1.0f, D_0023FCA0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    }
    func_089900();
    D_0023FB90[slot].box = saved;
}
