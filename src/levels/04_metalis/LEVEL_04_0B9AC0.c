/* RAC5 role
 * Symbol: func_0B9AC0
 * Name: DrawHelpTextBox
 * Kind: inferred
 * Subsystem: HUD / Help text
 * Confidence: medium
 * Behavior: Draws the box of one help text slot. It returns when the slot
 *   has no opacity or its fade state is -1. It sets the draw color with an
 *   alpha from the opacity, narrows the box by the current width and height
 *   scale of the fade record, draws the box and one edge sprite on each side,
 *   and then restores the stored box.
 * Evidence: D_00342350 and D_00342460 are the text and fade records that
 *   LEVEL_01:0x0B39F8 fills when it shows a help text. func_0AD890 and
 *   func_0AD8F0 return the center and the width of a box, and func_0B4650
 *   receives a sprite number and a position. What the sprite numbers in
 *   D_002157A8 and D_002157B0 show is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0B9AC0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0B9AC0 */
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

extern int D_00215780[];
extern u32 D_00215788[];
extern float D_002157A0[];
extern int D_002157A8[];
extern int D_002157B0[];
extern u32 D_002157D0[];
extern u32 D_002157D8[];
extern Text D_00342350[];
extern Box D_003423F8[];
extern Box D_00342438[];
extern Fade D_00342460[];

extern int func_0BA558(int);
extern void func_0AE0D0(int, int);
extern int func_0B8920(void);
extern void func_0AE268(void);
extern void func_0AE650(void);
extern void func_0ADEF0(u32);
extern int func_0AD890(Box *);
extern int func_0AD8F0(Box *);
extern int func_0AD8C0(Box *);
extern void func_0B0EB8(Box *, float, float);
extern void func_0B4650(int, int, int, int, float, float, u32, float, float);
extern void func_0AE288(void);

static inline void DrawSprite(int sprite, int align, int x, int y, float scale_x, float scale_y, u32 color, float skew_x, float skew_y)
{
    func_0B4650(sprite, align, x, y, scale_x, scale_y, color, skew_x, skew_y);
}

void func_0B9AC0(int slot)
{
    Box saved;
    int offset;
    int half;

    func_0AE0D0(slot, func_0BA558(5));
    if (D_00215780[slot] == 0)
        return;
    if (D_00342460[slot].state == -1)
        return;
    offset = func_0B8920();
    func_0AE268();
    func_0AE650();
    func_0ADEF0((D_00215788[slot] & 0xFFFFFF) | ((D_00215780[slot] * 2 - 1) << 24));
    saved = D_00342350[slot].box;
    half = (int)(D_002157D8[slot] * (1.0f - D_00342460[slot].height)) >> 1;
    D_00342350[slot].box.bottom += offset - half;
    D_00342350[slot].box.top += offset + half;
    if (D_002157D0[slot] == 0) {
        D_00342350[slot].box.left = func_0AD890(&D_00342438[slot]) - (func_0AD8F0(&D_00342438[slot]) >> 1) * D_00342460[slot].width;
        D_00342350[slot].box.right = func_0AD890(&D_00342438[slot]) + (func_0AD8F0(&D_00342438[slot]) >> 1) * D_00342460[slot].width;
        func_0B0EB8(&D_00342350[slot].box, D_002157A0[slot], D_002157A0[slot]);
        DrawSprite(D_002157A8[slot], 1, D_00342350[slot].box.left, func_0AD8C0(&D_003423F8[slot]) + offset, 1.0f, D_00342460[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_002157B0[slot], 1, D_00342350[slot].box.right - 1, func_0AD8C0(&D_003423F8[slot]) + offset, 1.0f, D_00342460[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    } else {
        int center;
        int half_width;

        center = (short)func_0AD890(&D_00342438[slot]);
        half_width = ((D_002157D0[slot] >> 1) + 4) * D_00342460[slot].width;
        D_00342350[slot].box.left = center - half_width;
        D_00342350[slot].box.right = center + half_width;
        func_0B0EB8(&D_00342350[slot].box, D_002157A0[slot], D_002157A0[slot]);
        DrawSprite(D_002157A8[slot], 1, D_00342350[slot].box.left, func_0AD8C0(&D_00342438[slot]) + offset, 1.0f, D_00342460[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_002157B0[slot], 1, D_00342350[slot].box.right - 1, func_0AD8C0(&D_00342438[slot]) + offset, 1.0f, D_00342460[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    }
    func_0AE288();
    D_00342350[slot].box = saved;
}
