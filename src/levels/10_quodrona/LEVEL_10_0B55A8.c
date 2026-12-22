/* RAC5 role
 * Symbol: func_0B55A8
 * Name: DrawHelpTextBox
 * Kind: inferred
 * Subsystem: HUD / Help text
 * Confidence: medium
 * Behavior: Draws the box of one help text slot. It returns when the slot
 *   has no opacity or its fade state is -1. It sets the draw color with an
 *   alpha from the opacity, narrows the box by the current width and height
 *   scale of the fade record, draws the box and one edge sprite on each side,
 *   and then restores the stored box.
 * Evidence: D_00330F50 and D_00331060 are the text and fade records that
 *   LEVEL_01:0x0B39F8 fills when it shows a help text. func_0A9798 and
 *   func_0A97F8 return the center and the width of a box, and func_0B0518
 *   receives a sprite number and a position. What the sprite numbers in
 *   D_002052E8 and D_002052F0 show is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0B55A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0B55A8 */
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

extern int D_002052C0[];
extern u32 D_002052C8[];
extern float D_002052E0[];
extern int D_002052E8[];
extern int D_002052F0[];
extern u32 D_00205310[];
extern u32 D_00205318[];
extern Text D_00330F50[];
extern Box D_00330FF8[];
extern Box D_00331038[];
extern Fade D_00331060[];

extern int func_0B6040(int);
extern void func_0A9F98(int, int);
extern int func_0B4408(void);
extern void func_0AA130(void);
extern void func_0AA518(void);
extern void func_0A9DB8(u32);
extern int func_0A9798(Box *);
extern int func_0A97F8(Box *);
extern int func_0A97C8(Box *);
extern void func_0ACD80(Box *, float, float);
extern void func_0B0518(int, int, int, int, float, float, u32, float, float);
extern void func_0AA150(void);

static inline void DrawSprite(int sprite, int align, int x, int y, float scale_x, float scale_y, u32 color, float skew_x, float skew_y)
{
    func_0B0518(sprite, align, x, y, scale_x, scale_y, color, skew_x, skew_y);
}

void func_0B55A8(int slot)
{
    Box saved;
    int offset;
    int half;

    func_0A9F98(slot, func_0B6040(5));
    if (D_002052C0[slot] == 0)
        return;
    if (D_00331060[slot].state == -1)
        return;
    offset = func_0B4408();
    func_0AA130();
    func_0AA518();
    func_0A9DB8((D_002052C8[slot] & 0xFFFFFF) | ((D_002052C0[slot] * 2 - 1) << 24));
    saved = D_00330F50[slot].box;
    half = (int)(D_00205318[slot] * (1.0f - D_00331060[slot].height)) >> 1;
    D_00330F50[slot].box.bottom += offset - half;
    D_00330F50[slot].box.top += offset + half;
    if (D_00205310[slot] == 0) {
        D_00330F50[slot].box.left = func_0A9798(&D_00331038[slot]) - (func_0A97F8(&D_00331038[slot]) >> 1) * D_00331060[slot].width;
        D_00330F50[slot].box.right = func_0A9798(&D_00331038[slot]) + (func_0A97F8(&D_00331038[slot]) >> 1) * D_00331060[slot].width;
        func_0ACD80(&D_00330F50[slot].box, D_002052E0[slot], D_002052E0[slot]);
        DrawSprite(D_002052E8[slot], 1, D_00330F50[slot].box.left, func_0A97C8(&D_00330FF8[slot]) + offset, 1.0f, D_00331060[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_002052F0[slot], 1, D_00330F50[slot].box.right - 1, func_0A97C8(&D_00330FF8[slot]) + offset, 1.0f, D_00331060[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    } else {
        int center;
        int half_width;

        center = (short)func_0A9798(&D_00331038[slot]);
        half_width = ((D_00205310[slot] >> 1) + 4) * D_00331060[slot].width;
        D_00330F50[slot].box.left = center - half_width;
        D_00330F50[slot].box.right = center + half_width;
        func_0ACD80(&D_00330F50[slot].box, D_002052E0[slot], D_002052E0[slot]);
        DrawSprite(D_002052E8[slot], 1, D_00330F50[slot].box.left, func_0A97C8(&D_00331038[slot]) + offset, 1.0f, D_00331060[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_002052F0[slot], 1, D_00330F50[slot].box.right - 1, func_0A97C8(&D_00331038[slot]) + offset, 1.0f, D_00331060[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    }
    func_0AA150();
    D_00330F50[slot].box = saved;
}
