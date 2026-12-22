/* RAC5 role
 * Symbol: func_0B1680
 * Name: DrawHelpTextBox
 * Kind: inferred
 * Subsystem: HUD / Help text
 * Confidence: medium
 * Behavior: Draws the box of one help text slot. It returns when the slot
 *   has no opacity or its fade state is -1. It sets the draw color with an
 *   alpha from the opacity, narrows the box by the current width and height
 *   scale of the fade record, draws the box and one edge sprite on each side,
 *   and then restores the stored box.
 * Evidence: D_0030F2D0 and D_0030F3E0 are the text and fade records that
 *   LEVEL_01:0x0B39F8 fills when it shows a help text. func_0A5930 and
 *   func_0A5990 return the center and the width of a box, and func_0AC6B0
 *   receives a sprite number and a position. What the sprite numbers in
 *   D_001E60E8 and D_001E60F0 show is not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0B1680; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0B1680 */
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

extern int D_001E60C0[];
extern u32 D_001E60C8[];
extern float D_001E60E0[];
extern int D_001E60E8[];
extern int D_001E60F0[];
extern u32 D_001E6110[];
extern u32 D_001E6118[];
extern Text D_0030F2D0[];
extern Box D_0030F378[];
extern Box D_0030F3B8[];
extern Fade D_0030F3E0[];

extern int func_0B2118(int);
extern void func_0A6130(int, int);
extern int func_0B04E0(void);
extern void func_0A62C8(void);
extern void func_0A66B0(void);
extern void func_0A5F50(u32);
extern int func_0A5930(Box *);
extern int func_0A5990(Box *);
extern int func_0A5960(Box *);
extern void func_0A8F18(Box *, float, float);
extern void func_0AC6B0(int, int, int, int, float, float, u32, float, float);
extern void func_0A62E8(void);

static inline void DrawSprite(int sprite, int align, int x, int y, float scale_x, float scale_y, u32 color, float skew_x, float skew_y)
{
    func_0AC6B0(sprite, align, x, y, scale_x, scale_y, color, skew_x, skew_y);
}

void func_0B1680(int slot)
{
    Box saved;
    int offset;
    int half;

    func_0A6130(slot, func_0B2118(5));
    if (D_001E60C0[slot] == 0)
        return;
    if (D_0030F3E0[slot].state == -1)
        return;
    offset = func_0B04E0();
    func_0A62C8();
    func_0A66B0();
    func_0A5F50((D_001E60C8[slot] & 0xFFFFFF) | ((D_001E60C0[slot] * 2 - 1) << 24));
    saved = D_0030F2D0[slot].box;
    half = (int)(D_001E6118[slot] * (1.0f - D_0030F3E0[slot].height)) >> 1;
    D_0030F2D0[slot].box.bottom += offset - half;
    D_0030F2D0[slot].box.top += offset + half;
    if (D_001E6110[slot] == 0) {
        D_0030F2D0[slot].box.left = func_0A5930(&D_0030F3B8[slot]) - (func_0A5990(&D_0030F3B8[slot]) >> 1) * D_0030F3E0[slot].width;
        D_0030F2D0[slot].box.right = func_0A5930(&D_0030F3B8[slot]) + (func_0A5990(&D_0030F3B8[slot]) >> 1) * D_0030F3E0[slot].width;
        func_0A8F18(&D_0030F2D0[slot].box, D_001E60E0[slot], D_001E60E0[slot]);
        DrawSprite(D_001E60E8[slot], 1, D_0030F2D0[slot].box.left, func_0A5960(&D_0030F378[slot]) + offset, 1.0f, D_0030F3E0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_001E60F0[slot], 1, D_0030F2D0[slot].box.right - 1, func_0A5960(&D_0030F378[slot]) + offset, 1.0f, D_0030F3E0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    } else {
        int center;
        int half_width;

        center = (short)func_0A5930(&D_0030F3B8[slot]);
        half_width = ((D_001E6110[slot] >> 1) + 4) * D_0030F3E0[slot].width;
        D_0030F2D0[slot].box.left = center - half_width;
        D_0030F2D0[slot].box.right = center + half_width;
        func_0A8F18(&D_0030F2D0[slot].box, D_001E60E0[slot], D_001E60E0[slot]);
        DrawSprite(D_001E60E8[slot], 1, D_0030F2D0[slot].box.left, func_0A5960(&D_0030F3B8[slot]) + offset, 1.0f, D_0030F3E0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_001E60F0[slot], 1, D_0030F2D0[slot].box.right - 1, func_0A5960(&D_0030F3B8[slot]) + offset, 1.0f, D_0030F3E0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    }
    func_0A62E8();
    D_0030F2D0[slot].box = saved;
}
