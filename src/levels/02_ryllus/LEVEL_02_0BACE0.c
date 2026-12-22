/* RAC5 role
 * Symbol: func_0BACE0
 * Name: DrawHelpTextBox
 * Kind: inferred
 * Subsystem: HUD / Help text
 * Confidence: medium
 * Behavior: Draws the box of one help text slot. It returns when the slot
 *   has no opacity or its fade state is -1. It sets the draw color with an
 *   alpha from the opacity, narrows the box by the current width and height
 *   scale of the fade record, draws the box and one edge sprite on each side,
 *   and then restores the stored box.
 * Evidence: D_0033F050 and D_0033F160 are the text and fade records that
 *   LEVEL_01:0x0B39F8 fills when it shows a help text. func_0AEF90 and
 *   func_0AEFF0 return the center and the width of a box, and func_0B5D10
 *   receives a sprite number and a position. What the sprite numbers in
 *   D_002112A8 and D_002112B0 show is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0BACE0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0BACE0 */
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

extern int D_00211280[];
extern u32 D_00211288[];
extern float D_002112A0[];
extern int D_002112A8[];
extern int D_002112B0[];
extern u32 D_002112D0[];
extern u32 D_002112D8[];
extern Text D_0033F050[];
extern Box D_0033F0F8[];
extern Box D_0033F138[];
extern Fade D_0033F160[];

extern int func_0BB778(int);
extern void func_0AF790(int, int);
extern int func_0B9B40(void);
extern void func_0AF928(void);
extern void func_0AFD10(void);
extern void func_0AF5B0(u32);
extern int func_0AEF90(Box *);
extern int func_0AEFF0(Box *);
extern int func_0AEFC0(Box *);
extern void func_0B2578(Box *, float, float);
extern void func_0B5D10(int, int, int, int, float, float, u32, float, float);
extern void func_0AF948(void);

static inline void DrawSprite(int sprite, int align, int x, int y, float scale_x, float scale_y, u32 color, float skew_x, float skew_y)
{
    func_0B5D10(sprite, align, x, y, scale_x, scale_y, color, skew_x, skew_y);
}

void func_0BACE0(int slot)
{
    Box saved;
    int offset;
    int half;

    func_0AF790(slot, func_0BB778(5));
    if (D_00211280[slot] == 0)
        return;
    if (D_0033F160[slot].state == -1)
        return;
    offset = func_0B9B40();
    func_0AF928();
    func_0AFD10();
    func_0AF5B0((D_00211288[slot] & 0xFFFFFF) | ((D_00211280[slot] * 2 - 1) << 24));
    saved = D_0033F050[slot].box;
    half = (int)(D_002112D8[slot] * (1.0f - D_0033F160[slot].height)) >> 1;
    D_0033F050[slot].box.bottom += offset - half;
    D_0033F050[slot].box.top += offset + half;
    if (D_002112D0[slot] == 0) {
        D_0033F050[slot].box.left = func_0AEF90(&D_0033F138[slot]) - (func_0AEFF0(&D_0033F138[slot]) >> 1) * D_0033F160[slot].width;
        D_0033F050[slot].box.right = func_0AEF90(&D_0033F138[slot]) + (func_0AEFF0(&D_0033F138[slot]) >> 1) * D_0033F160[slot].width;
        func_0B2578(&D_0033F050[slot].box, D_002112A0[slot], D_002112A0[slot]);
        DrawSprite(D_002112A8[slot], 1, D_0033F050[slot].box.left, func_0AEFC0(&D_0033F0F8[slot]) + offset, 1.0f, D_0033F160[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_002112B0[slot], 1, D_0033F050[slot].box.right - 1, func_0AEFC0(&D_0033F0F8[slot]) + offset, 1.0f, D_0033F160[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    } else {
        int center;
        int half_width;

        center = (short)func_0AEF90(&D_0033F138[slot]);
        half_width = ((D_002112D0[slot] >> 1) + 4) * D_0033F160[slot].width;
        D_0033F050[slot].box.left = center - half_width;
        D_0033F050[slot].box.right = center + half_width;
        func_0B2578(&D_0033F050[slot].box, D_002112A0[slot], D_002112A0[slot]);
        DrawSprite(D_002112A8[slot], 1, D_0033F050[slot].box.left, func_0AEFC0(&D_0033F138[slot]) + offset, 1.0f, D_0033F160[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_002112B0[slot], 1, D_0033F050[slot].box.right - 1, func_0AEFC0(&D_0033F138[slot]) + offset, 1.0f, D_0033F160[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    }
    func_0AF948();
    D_0033F050[slot].box = saved;
}
