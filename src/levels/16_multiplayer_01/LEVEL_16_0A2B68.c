/* RAC5 role
 * Symbol: func_0A2B68
 * Name: DrawHelpTextBox
 * Kind: inferred
 * Subsystem: HUD / Help text
 * Confidence: medium
 * Behavior: Draws the box of one help text slot. It returns when the slot
 *   has no opacity or its fade state is -1. It sets the draw color with an
 *   alpha from the opacity, narrows the box by the current width and height
 *   scale of the fade record, draws the box and one edge sprite on each side,
 *   and then restores the stored box.
 * Evidence: D_00275E50 and D_00276360 are the text and fade records that
 *   LEVEL_01:0x0B39F8 fills when it shows a help text. func_096D10 and
 *   func_096D70 return the center and the width of a box, and func_09DAF0
 *   receives a sprite number and a position. What the sprite numbers in
 *   D_001AA328 and D_001AA330 show is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0A2B68; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0A2B68 */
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

extern int D_001AA300[];
extern u32 D_001AA308[];
extern float D_001AA320[];
extern int D_001AA328[];
extern int D_001AA330[];
extern u32 D_001AA350[];
extern u32 D_001AA358[];
extern Text D_00275E50[];
extern Box D_00275EF8[];
extern Box D_00275F38[];
extern Fade D_00276360[];

extern int func_0A3D48(int);
extern void func_097540(int, int);
extern int func_0A1B98(void);
extern void func_097708(void);
extern void func_097AF0(void);
extern void func_097360(u32);
extern int func_096D10(Box *);
extern int func_096D70(Box *);
extern int func_096D40(Box *);
extern void func_09A358(Box *, float, float);
extern void func_09DAF0(int, int, int, int, float, float, u32, float, float);
extern void func_097728(void);

static inline void DrawSprite(int sprite, int align, int x, int y, float scale_x, float scale_y, u32 color, float skew_x, float skew_y)
{
    func_09DAF0(sprite, align, x, y, scale_x, scale_y, color, skew_x, skew_y);
}

void func_0A2B68(int slot)
{
    Box saved;
    int offset;
    int half;

    func_097540(slot, func_0A3D48(5));
    if (D_001AA300[slot] == 0)
        return;
    if (D_00276360[slot].state == -1)
        return;
    offset = func_0A1B98();
    func_097708();
    func_097AF0();
    func_097360((D_001AA308[slot] & 0xFFFFFF) | ((D_001AA300[slot] * 2 - 1) << 24));
    saved = D_00275E50[slot].box;
    half = (int)(D_001AA358[slot] * (1.0f - D_00276360[slot].height)) >> 1;
    D_00275E50[slot].box.bottom += offset - half;
    D_00275E50[slot].box.top += offset + half;
    if (D_001AA350[slot] == 0) {
        D_00275E50[slot].box.left = func_096D10(&D_00275F38[slot]) - (func_096D70(&D_00275F38[slot]) >> 1) * D_00276360[slot].width;
        D_00275E50[slot].box.right = func_096D10(&D_00275F38[slot]) + (func_096D70(&D_00275F38[slot]) >> 1) * D_00276360[slot].width;
        func_09A358(&D_00275E50[slot].box, D_001AA320[slot], D_001AA320[slot]);
        DrawSprite(D_001AA328[slot], 1, D_00275E50[slot].box.left, func_096D40(&D_00275EF8[slot]) + offset, 1.0f, D_00276360[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_001AA330[slot], 1, D_00275E50[slot].box.right - 1, func_096D40(&D_00275EF8[slot]) + offset, 1.0f, D_00276360[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    } else {
        int center;
        int half_width;

        center = (short)func_096D10(&D_00275F38[slot]);
        half_width = ((D_001AA350[slot] >> 1) + 4) * D_00276360[slot].width;
        D_00275E50[slot].box.left = center - half_width;
        D_00275E50[slot].box.right = center + half_width;
        func_09A358(&D_00275E50[slot].box, D_001AA320[slot], D_001AA320[slot]);
        DrawSprite(D_001AA328[slot], 1, D_00275E50[slot].box.left, func_096D40(&D_00275F38[slot]) + offset, 1.0f, D_00276360[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_001AA330[slot], 1, D_00275E50[slot].box.right - 1, func_096D40(&D_00275F38[slot]) + offset, 1.0f, D_00276360[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    }
    func_097728();
    D_00275E50[slot].box = saved;
}
