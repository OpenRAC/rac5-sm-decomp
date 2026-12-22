/* RAC5 role
 * Symbol: func_0B43D0
 * Name: DrawHelpTextBox
 * Kind: inferred
 * Subsystem: HUD / Help text
 * Confidence: medium
 * Behavior: Draws the box of one help text slot. It returns when the slot
 *   has no opacity or its fade state is -1. It sets the draw color with an
 *   alpha from the opacity, narrows the box by the current width and height
 *   scale of the fade record, draws the box and one edge sprite on each side,
 *   and then restores the stored box.
 * Evidence: D_00327B50 and D_00327C60 are the text and fade records that
 *   LEVEL_01:0x0B39F8 fills when it shows a help text. func_0A8680 and
 *   func_0A86E0 return the center and the width of a box, and func_0AF400
 *   receives a sprite number and a position. What the sprite numbers in
 *   D_001FC2E8 and D_001FC2F0 show is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0B43D0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0B43D0 */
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

extern int D_001FC2C0[];
extern u32 D_001FC2C8[];
extern float D_001FC2E0[];
extern int D_001FC2E8[];
extern int D_001FC2F0[];
extern u32 D_001FC310[];
extern u32 D_001FC318[];
extern Text D_00327B50[];
extern Box D_00327BF8[];
extern Box D_00327C38[];
extern Fade D_00327C60[];

extern int func_0B4E68(int);
extern void func_0A8E80(int, int);
extern int func_0B3230(void);
extern void func_0A9018(void);
extern void func_0A9400(void);
extern void func_0A8CA0(u32);
extern int func_0A8680(Box *);
extern int func_0A86E0(Box *);
extern int func_0A86B0(Box *);
extern void func_0ABC68(Box *, float, float);
extern void func_0AF400(int, int, int, int, float, float, u32, float, float);
extern void func_0A9038(void);

static inline void DrawSprite(int sprite, int align, int x, int y, float scale_x, float scale_y, u32 color, float skew_x, float skew_y)
{
    func_0AF400(sprite, align, x, y, scale_x, scale_y, color, skew_x, skew_y);
}

void func_0B43D0(int slot)
{
    Box saved;
    int offset;
    int half;

    func_0A8E80(slot, func_0B4E68(5));
    if (D_001FC2C0[slot] == 0)
        return;
    if (D_00327C60[slot].state == -1)
        return;
    offset = func_0B3230();
    func_0A9018();
    func_0A9400();
    func_0A8CA0((D_001FC2C8[slot] & 0xFFFFFF) | ((D_001FC2C0[slot] * 2 - 1) << 24));
    saved = D_00327B50[slot].box;
    half = (int)(D_001FC318[slot] * (1.0f - D_00327C60[slot].height)) >> 1;
    D_00327B50[slot].box.bottom += offset - half;
    D_00327B50[slot].box.top += offset + half;
    if (D_001FC310[slot] == 0) {
        D_00327B50[slot].box.left = func_0A8680(&D_00327C38[slot]) - (func_0A86E0(&D_00327C38[slot]) >> 1) * D_00327C60[slot].width;
        D_00327B50[slot].box.right = func_0A8680(&D_00327C38[slot]) + (func_0A86E0(&D_00327C38[slot]) >> 1) * D_00327C60[slot].width;
        func_0ABC68(&D_00327B50[slot].box, D_001FC2E0[slot], D_001FC2E0[slot]);
        DrawSprite(D_001FC2E8[slot], 1, D_00327B50[slot].box.left, func_0A86B0(&D_00327BF8[slot]) + offset, 1.0f, D_00327C60[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_001FC2F0[slot], 1, D_00327B50[slot].box.right - 1, func_0A86B0(&D_00327BF8[slot]) + offset, 1.0f, D_00327C60[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    } else {
        int center;
        int half_width;

        center = (short)func_0A8680(&D_00327C38[slot]);
        half_width = ((D_001FC310[slot] >> 1) + 4) * D_00327C60[slot].width;
        D_00327B50[slot].box.left = center - half_width;
        D_00327B50[slot].box.right = center + half_width;
        func_0ABC68(&D_00327B50[slot].box, D_001FC2E0[slot], D_001FC2E0[slot]);
        DrawSprite(D_001FC2E8[slot], 1, D_00327B50[slot].box.left, func_0A86B0(&D_00327C38[slot]) + offset, 1.0f, D_00327C60[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_001FC2F0[slot], 1, D_00327B50[slot].box.right - 1, func_0A86B0(&D_00327C38[slot]) + offset, 1.0f, D_00327C60[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    }
    func_0A9038();
    D_00327B50[slot].box = saved;
}
