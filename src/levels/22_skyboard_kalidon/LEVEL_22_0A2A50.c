/* RAC5 role
 * Symbol: func_0A2A50
 * Name: DrawHelpTextBox
 * Kind: inferred
 * Subsystem: HUD / Help text
 * Confidence: medium
 * Behavior: Draws the box of one help text slot. It returns when the slot
 *   has no opacity or its fade state is -1. It sets the draw color with an
 *   alpha from the opacity, narrows the box by the current width and height
 *   scale of the fade record, draws the box and one edge sprite on each side,
 *   and then restores the stored box.
 * Evidence: D_0027D710 and D_0027D820 are the text and fade records that
 *   LEVEL_01:0x0B39F8 fills when it shows a help text. func_096C90 and
 *   func_096CF0 return the center and the width of a box, and func_09DA10
 *   receives a sprite number and a position. What the sprite numbers in
 *   D_0015B668 and D_0015B670 show is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0A2A50; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0A2A50 */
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

extern int D_0015B640[];
extern u32 D_0015B648[];
extern float D_0015B660[];
extern int D_0015B668[];
extern int D_0015B670[];
extern u32 D_0015B690[];
extern u32 D_0015B698[];
extern Text D_0027D710[];
extern Box D_0027D7B8[];
extern Box D_0027D7F8[];
extern Fade D_0027D820[];

extern int func_0A3460(int);
extern void func_097490(int, int);
extern int func_0A18B0(void);
extern void func_097628(void);
extern void func_097A10(void);
extern void func_0972B0(u32);
extern int func_096C90(Box *);
extern int func_096CF0(Box *);
extern int func_096CC0(Box *);
extern void func_09A278(Box *, float, float);
extern void func_09DA10(int, int, int, int, float, float, u32, float, float);
extern void func_097648(void);

static inline void DrawSprite(int sprite, int align, int x, int y, float scale_x, float scale_y, u32 color, float skew_x, float skew_y)
{
    func_09DA10(sprite, align, x, y, scale_x, scale_y, color, skew_x, skew_y);
}

void func_0A2A50(int slot)
{
    Box saved;
    int offset;
    int half;

    func_097490(slot, func_0A3460(5));
    if (D_0015B640[slot] == 0)
        return;
    if (D_0027D820[slot].state == -1)
        return;
    offset = func_0A18B0();
    func_097628();
    func_097A10();
    func_0972B0((D_0015B648[slot] & 0xFFFFFF) | ((D_0015B640[slot] * 2 - 1) << 24));
    saved = D_0027D710[slot].box;
    half = (int)(D_0015B698[slot] * (1.0f - D_0027D820[slot].height)) >> 1;
    D_0027D710[slot].box.bottom += offset - half;
    D_0027D710[slot].box.top += offset + half;
    if (D_0015B690[slot] == 0) {
        D_0027D710[slot].box.left = func_096C90(&D_0027D7F8[slot]) - (func_096CF0(&D_0027D7F8[slot]) >> 1) * D_0027D820[slot].width;
        D_0027D710[slot].box.right = func_096C90(&D_0027D7F8[slot]) + (func_096CF0(&D_0027D7F8[slot]) >> 1) * D_0027D820[slot].width;
        func_09A278(&D_0027D710[slot].box, D_0015B660[slot], D_0015B660[slot]);
        DrawSprite(D_0015B668[slot], 1, D_0027D710[slot].box.left, func_096CC0(&D_0027D7B8[slot]) + offset, 1.0f, D_0027D820[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_0015B670[slot], 1, D_0027D710[slot].box.right - 1, func_096CC0(&D_0027D7B8[slot]) + offset, 1.0f, D_0027D820[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    } else {
        int center;
        int half_width;

        center = (short)func_096C90(&D_0027D7F8[slot]);
        half_width = ((D_0015B690[slot] >> 1) + 4) * D_0027D820[slot].width;
        D_0027D710[slot].box.left = center - half_width;
        D_0027D710[slot].box.right = center + half_width;
        func_09A278(&D_0027D710[slot].box, D_0015B660[slot], D_0015B660[slot]);
        DrawSprite(D_0015B668[slot], 1, D_0027D710[slot].box.left, func_096CC0(&D_0027D7F8[slot]) + offset, 1.0f, D_0027D820[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_0015B670[slot], 1, D_0027D710[slot].box.right - 1, func_096CC0(&D_0027D7F8[slot]) + offset, 1.0f, D_0027D820[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    }
    func_097648();
    D_0027D710[slot].box = saved;
}
