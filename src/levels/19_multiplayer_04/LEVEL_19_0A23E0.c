/* RAC5 role
 * Symbol: func_0A23E0
 * Name: DrawHelpTextBox
 * Kind: inferred
 * Subsystem: HUD / Help text
 * Confidence: medium
 * Behavior: Draws the box of one help text slot. It returns when the slot
 *   has no opacity or its fade state is -1. It sets the draw color with an
 *   alpha from the opacity, narrows the box by the current width and height
 *   scale of the fade record, draws the box and one edge sprite on each side,
 *   and then restores the stored box.
 * Evidence: D_00275FD0 and D_002764E0 are the text and fade records that
 *   LEVEL_01:0x0B39F8 fills when it shows a help text. func_0965A0 and
 *   func_096600 return the center and the width of a box, and func_09D380
 *   receives a sprite number and a position. What the sprite numbers in
 *   D_001AB4A8 and D_001AB4B0 show is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0A23E0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0A23E0 */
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

extern int D_001AB480[];
extern u32 D_001AB488[];
extern float D_001AB4A0[];
extern int D_001AB4A8[];
extern int D_001AB4B0[];
extern u32 D_001AB4D0[];
extern u32 D_001AB4D8[];
extern Text D_00275FD0[];
extern Box D_00276078[];
extern Box D_002760B8[];
extern Fade D_002764E0[];

extern int func_0A35C0(int);
extern void func_096DD0(int, int);
extern int func_0A1428(void);
extern void func_096F98(void);
extern void func_097380(void);
extern void func_096BF0(u32);
extern int func_0965A0(Box *);
extern int func_096600(Box *);
extern int func_0965D0(Box *);
extern void func_099BE8(Box *, float, float);
extern void func_09D380(int, int, int, int, float, float, u32, float, float);
extern void func_096FB8(void);

static inline void DrawSprite(int sprite, int align, int x, int y, float scale_x, float scale_y, u32 color, float skew_x, float skew_y)
{
    func_09D380(sprite, align, x, y, scale_x, scale_y, color, skew_x, skew_y);
}

void func_0A23E0(int slot)
{
    Box saved;
    int offset;
    int half;

    func_096DD0(slot, func_0A35C0(5));
    if (D_001AB480[slot] == 0)
        return;
    if (D_002764E0[slot].state == -1)
        return;
    offset = func_0A1428();
    func_096F98();
    func_097380();
    func_096BF0((D_001AB488[slot] & 0xFFFFFF) | ((D_001AB480[slot] * 2 - 1) << 24));
    saved = D_00275FD0[slot].box;
    half = (int)(D_001AB4D8[slot] * (1.0f - D_002764E0[slot].height)) >> 1;
    D_00275FD0[slot].box.bottom += offset - half;
    D_00275FD0[slot].box.top += offset + half;
    if (D_001AB4D0[slot] == 0) {
        D_00275FD0[slot].box.left = func_0965A0(&D_002760B8[slot]) - (func_096600(&D_002760B8[slot]) >> 1) * D_002764E0[slot].width;
        D_00275FD0[slot].box.right = func_0965A0(&D_002760B8[slot]) + (func_096600(&D_002760B8[slot]) >> 1) * D_002764E0[slot].width;
        func_099BE8(&D_00275FD0[slot].box, D_001AB4A0[slot], D_001AB4A0[slot]);
        DrawSprite(D_001AB4A8[slot], 1, D_00275FD0[slot].box.left, func_0965D0(&D_00276078[slot]) + offset, 1.0f, D_002764E0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_001AB4B0[slot], 1, D_00275FD0[slot].box.right - 1, func_0965D0(&D_00276078[slot]) + offset, 1.0f, D_002764E0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    } else {
        int center;
        int half_width;

        center = (short)func_0965A0(&D_002760B8[slot]);
        half_width = ((D_001AB4D0[slot] >> 1) + 4) * D_002764E0[slot].width;
        D_00275FD0[slot].box.left = center - half_width;
        D_00275FD0[slot].box.right = center + half_width;
        func_099BE8(&D_00275FD0[slot].box, D_001AB4A0[slot], D_001AB4A0[slot]);
        DrawSprite(D_001AB4A8[slot], 1, D_00275FD0[slot].box.left, func_0965D0(&D_002760B8[slot]) + offset, 1.0f, D_002764E0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_001AB4B0[slot], 1, D_00275FD0[slot].box.right - 1, func_0965D0(&D_002760B8[slot]) + offset, 1.0f, D_002764E0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    }
    func_096FB8();
    D_00275FD0[slot].box = saved;
}
