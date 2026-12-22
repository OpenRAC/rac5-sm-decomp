/* RAC5 role
 * Symbol: func_0B6430
 * Name: DrawHelpTextBox
 * Kind: inferred
 * Subsystem: HUD / Help text
 * Confidence: medium
 * Behavior: Draws the box of one help text slot. It returns when the slot
 *   has no opacity or its fade state is -1. It sets the draw color with an
 *   alpha from the opacity, narrows the box by the current width and height
 *   scale of the fade record, draws the box and one edge sprite on each side,
 *   and then restores the stored box.
 * Evidence: D_0033D450 and D_0033D560 are the text and fade records that
 *   LEVEL_01:0x0B39F8 fills when it shows a help text. func_0AA680 and
 *   func_0AA6E0 return the center and the width of a box, and func_0B1400
 *   receives a sprite number and a position. What the sprite numbers in
 *   D_002105E8 and D_002105F0 show is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0B6430; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0B6430 */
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

extern int D_002105C0[];
extern u32 D_002105C8[];
extern float D_002105E0[];
extern int D_002105E8[];
extern int D_002105F0[];
extern u32 D_00210610[];
extern u32 D_00210618[];
extern Text D_0033D450[];
extern Box D_0033D4F8[];
extern Box D_0033D538[];
extern Fade D_0033D560[];

extern int func_0B6EC8(int);
extern void func_0AAE80(int, int);
extern int func_0B5290(void);
extern void func_0AB018(void);
extern void func_0AB400(void);
extern void func_0AACA0(u32);
extern int func_0AA680(Box *);
extern int func_0AA6E0(Box *);
extern int func_0AA6B0(Box *);
extern void func_0ADC68(Box *, float, float);
extern void func_0B1400(int, int, int, int, float, float, u32, float, float);
extern void func_0AB038(void);

static inline void DrawSprite(int sprite, int align, int x, int y, float scale_x, float scale_y, u32 color, float skew_x, float skew_y)
{
    func_0B1400(sprite, align, x, y, scale_x, scale_y, color, skew_x, skew_y);
}

void func_0B6430(int slot)
{
    Box saved;
    int offset;
    int half;

    func_0AAE80(slot, func_0B6EC8(5));
    if (D_002105C0[slot] == 0)
        return;
    if (D_0033D560[slot].state == -1)
        return;
    offset = func_0B5290();
    func_0AB018();
    func_0AB400();
    func_0AACA0((D_002105C8[slot] & 0xFFFFFF) | ((D_002105C0[slot] * 2 - 1) << 24));
    saved = D_0033D450[slot].box;
    half = (int)(D_00210618[slot] * (1.0f - D_0033D560[slot].height)) >> 1;
    D_0033D450[slot].box.bottom += offset - half;
    D_0033D450[slot].box.top += offset + half;
    if (D_00210610[slot] == 0) {
        D_0033D450[slot].box.left = func_0AA680(&D_0033D538[slot]) - (func_0AA6E0(&D_0033D538[slot]) >> 1) * D_0033D560[slot].width;
        D_0033D450[slot].box.right = func_0AA680(&D_0033D538[slot]) + (func_0AA6E0(&D_0033D538[slot]) >> 1) * D_0033D560[slot].width;
        func_0ADC68(&D_0033D450[slot].box, D_002105E0[slot], D_002105E0[slot]);
        DrawSprite(D_002105E8[slot], 1, D_0033D450[slot].box.left, func_0AA6B0(&D_0033D4F8[slot]) + offset, 1.0f, D_0033D560[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_002105F0[slot], 1, D_0033D450[slot].box.right - 1, func_0AA6B0(&D_0033D4F8[slot]) + offset, 1.0f, D_0033D560[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    } else {
        int center;
        int half_width;

        center = (short)func_0AA680(&D_0033D538[slot]);
        half_width = ((D_00210610[slot] >> 1) + 4) * D_0033D560[slot].width;
        D_0033D450[slot].box.left = center - half_width;
        D_0033D450[slot].box.right = center + half_width;
        func_0ADC68(&D_0033D450[slot].box, D_002105E0[slot], D_002105E0[slot]);
        DrawSprite(D_002105E8[slot], 1, D_0033D450[slot].box.left, func_0AA6B0(&D_0033D538[slot]) + offset, 1.0f, D_0033D560[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_002105F0[slot], 1, D_0033D450[slot].box.right - 1, func_0AA6B0(&D_0033D538[slot]) + offset, 1.0f, D_0033D560[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    }
    func_0AB038();
    D_0033D450[slot].box = saved;
}
