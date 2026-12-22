/* RAC5 role
 * Symbol: func_0BF1A8
 * Name: DrawHelpTextBox
 * Kind: inferred
 * Subsystem: HUD / Help text
 * Confidence: medium
 * Behavior: Draws the box of one help text slot. It returns when the slot
 *   has no opacity or its fade state is -1. It sets the draw color with an
 *   alpha from the opacity, narrows the box by the current width and height
 *   scale of the fade record, draws the box and one edge sprite on each side,
 *   and then restores the stored box.
 * Evidence: D_00376DD0 and D_00376EE0 are the text and fade records that
 *   LEVEL_01:0x0B39F8 fills when it shows a help text. func_0B2F78 and
 *   func_0B2FD8 return the center and the width of a box, and func_0B9D38
 *   receives a sprite number and a position. What the sprite numbers in
 *   D_002451A8 and D_002451B0 show is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0BF1A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0BF1A8 */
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

extern int D_00245180[];
extern u32 D_00245188[];
extern float D_002451A0[];
extern int D_002451A8[];
extern int D_002451B0[];
extern u32 D_002451D0[];
extern u32 D_002451D8[];
extern Text D_00376DD0[];
extern Box D_00376E78[];
extern Box D_00376EB8[];
extern Fade D_00376EE0[];

extern int func_0BFC40(int);
extern void func_0B37B8(int, int);
extern int func_0BE008(void);
extern void func_0B3950(void);
extern void func_0B3D38(void);
extern void func_0B35D8(u32);
extern int func_0B2F78(Box *);
extern int func_0B2FD8(Box *);
extern int func_0B2FA8(Box *);
extern void func_0B65A0(Box *, float, float);
extern void func_0B9D38(int, int, int, int, float, float, u32, float, float);
extern void func_0B3970(void);

static inline void DrawSprite(int sprite, int align, int x, int y, float scale_x, float scale_y, u32 color, float skew_x, float skew_y)
{
    func_0B9D38(sprite, align, x, y, scale_x, scale_y, color, skew_x, skew_y);
}

void func_0BF1A8(int slot)
{
    Box saved;
    int offset;
    int half;

    func_0B37B8(slot, func_0BFC40(5));
    if (D_00245180[slot] == 0)
        return;
    if (D_00376EE0[slot].state == -1)
        return;
    offset = func_0BE008();
    func_0B3950();
    func_0B3D38();
    func_0B35D8((D_00245188[slot] & 0xFFFFFF) | ((D_00245180[slot] * 2 - 1) << 24));
    saved = D_00376DD0[slot].box;
    half = (int)(D_002451D8[slot] * (1.0f - D_00376EE0[slot].height)) >> 1;
    D_00376DD0[slot].box.bottom += offset - half;
    D_00376DD0[slot].box.top += offset + half;
    if (D_002451D0[slot] == 0) {
        D_00376DD0[slot].box.left = func_0B2F78(&D_00376EB8[slot]) - (func_0B2FD8(&D_00376EB8[slot]) >> 1) * D_00376EE0[slot].width;
        D_00376DD0[slot].box.right = func_0B2F78(&D_00376EB8[slot]) + (func_0B2FD8(&D_00376EB8[slot]) >> 1) * D_00376EE0[slot].width;
        func_0B65A0(&D_00376DD0[slot].box, D_002451A0[slot], D_002451A0[slot]);
        DrawSprite(D_002451A8[slot], 1, D_00376DD0[slot].box.left, func_0B2FA8(&D_00376E78[slot]) + offset, 1.0f, D_00376EE0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_002451B0[slot], 1, D_00376DD0[slot].box.right - 1, func_0B2FA8(&D_00376E78[slot]) + offset, 1.0f, D_00376EE0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    } else {
        int center;
        int half_width;

        center = (short)func_0B2F78(&D_00376EB8[slot]);
        half_width = ((D_002451D0[slot] >> 1) + 4) * D_00376EE0[slot].width;
        D_00376DD0[slot].box.left = center - half_width;
        D_00376DD0[slot].box.right = center + half_width;
        func_0B65A0(&D_00376DD0[slot].box, D_002451A0[slot], D_002451A0[slot]);
        DrawSprite(D_002451A8[slot], 1, D_00376DD0[slot].box.left, func_0B2FA8(&D_00376EB8[slot]) + offset, 1.0f, D_00376EE0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_002451B0[slot], 1, D_00376DD0[slot].box.right - 1, func_0B2FA8(&D_00376EB8[slot]) + offset, 1.0f, D_00376EE0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    }
    func_0B3970();
    D_00376DD0[slot].box = saved;
}
