/* RAC5 role
 * Symbol: func_0ADC48
 * Name: DrawHelpTextBox
 * Kind: inferred
 * Subsystem: HUD / Help text
 * Confidence: medium
 * Behavior: Draws the box of one help text slot. It returns when the slot
 *   has no opacity or its fade state is -1. It sets the draw color with an
 *   alpha from the opacity, narrows the box by the current width and height
 *   scale of the fade record, draws the box and one edge sprite on each side,
 *   and then restores the stored box.
 * Evidence: D_002F3A10 and D_002F3B20 are the text and fade records that
 *   LEVEL_01:0x0B39F8 fills when it shows a help text. func_0A1EF8 and
 *   func_0A1F58 return the center and the width of a box, and func_0A8C78
 *   receives a sprite number and a position. What the sprite numbers in
 *   D_001CCF68 and D_001CCF70 show is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0ADC48; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0ADC48 */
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

extern int D_001CCF40[];
extern u32 D_001CCF48[];
extern float D_001CCF60[];
extern int D_001CCF68[];
extern int D_001CCF70[];
extern u32 D_001CCF90[];
extern u32 D_001CCF98[];
extern Text D_002F3A10[];
extern Box D_002F3AB8[];
extern Box D_002F3AF8[];
extern Fade D_002F3B20[];

extern int func_0AE6E0(int);
extern void func_0A26F8(int, int);
extern int func_0ACAA8(void);
extern void func_0A2890(void);
extern void func_0A2C78(void);
extern void func_0A2518(u32);
extern int func_0A1EF8(Box *);
extern int func_0A1F58(Box *);
extern int func_0A1F28(Box *);
extern void func_0A54E0(Box *, float, float);
extern void func_0A8C78(int, int, int, int, float, float, u32, float, float);
extern void func_0A28B0(void);

static inline void DrawSprite(int sprite, int align, int x, int y, float scale_x, float scale_y, u32 color, float skew_x, float skew_y)
{
    func_0A8C78(sprite, align, x, y, scale_x, scale_y, color, skew_x, skew_y);
}

void func_0ADC48(int slot)
{
    Box saved;
    int offset;
    int half;

    func_0A26F8(slot, func_0AE6E0(5));
    if (D_001CCF40[slot] == 0)
        return;
    if (D_002F3B20[slot].state == -1)
        return;
    offset = func_0ACAA8();
    func_0A2890();
    func_0A2C78();
    func_0A2518((D_001CCF48[slot] & 0xFFFFFF) | ((D_001CCF40[slot] * 2 - 1) << 24));
    saved = D_002F3A10[slot].box;
    half = (int)(D_001CCF98[slot] * (1.0f - D_002F3B20[slot].height)) >> 1;
    D_002F3A10[slot].box.bottom += offset - half;
    D_002F3A10[slot].box.top += offset + half;
    if (D_001CCF90[slot] == 0) {
        D_002F3A10[slot].box.left = func_0A1EF8(&D_002F3AF8[slot]) - (func_0A1F58(&D_002F3AF8[slot]) >> 1) * D_002F3B20[slot].width;
        D_002F3A10[slot].box.right = func_0A1EF8(&D_002F3AF8[slot]) + (func_0A1F58(&D_002F3AF8[slot]) >> 1) * D_002F3B20[slot].width;
        func_0A54E0(&D_002F3A10[slot].box, D_001CCF60[slot], D_001CCF60[slot]);
        DrawSprite(D_001CCF68[slot], 1, D_002F3A10[slot].box.left, func_0A1F28(&D_002F3AB8[slot]) + offset, 1.0f, D_002F3B20[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_001CCF70[slot], 1, D_002F3A10[slot].box.right - 1, func_0A1F28(&D_002F3AB8[slot]) + offset, 1.0f, D_002F3B20[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    } else {
        int center;
        int half_width;

        center = (short)func_0A1EF8(&D_002F3AF8[slot]);
        half_width = ((D_001CCF90[slot] >> 1) + 4) * D_002F3B20[slot].width;
        D_002F3A10[slot].box.left = center - half_width;
        D_002F3A10[slot].box.right = center + half_width;
        func_0A54E0(&D_002F3A10[slot].box, D_001CCF60[slot], D_001CCF60[slot]);
        DrawSprite(D_001CCF68[slot], 1, D_002F3A10[slot].box.left, func_0A1F28(&D_002F3AF8[slot]) + offset, 1.0f, D_002F3B20[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_001CCF70[slot], 1, D_002F3A10[slot].box.right - 1, func_0A1F28(&D_002F3AF8[slot]) + offset, 1.0f, D_002F3B20[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    }
    func_0A28B0();
    D_002F3A10[slot].box = saved;
}
