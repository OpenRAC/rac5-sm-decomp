/* RAC5 role
 * Symbol: func_0AB1B0
 * Name: DrawHelpTextBox
 * Kind: inferred
 * Subsystem: HUD / Help text
 * Confidence: medium
 * Behavior: Draws the box of one help text slot. It returns when the slot
 *   has no opacity or its fade state is -1. It sets the draw color with an
 *   alpha from the opacity, narrows the box by the current width and height
 *   scale of the fade record, draws the box and one edge sprite on each side,
 *   and then restores the stored box.
 * Evidence: D_002F8F90 and D_002F90A0 are the text and fade records that
 *   LEVEL_01:0x0B39F8 fills when it shows a help text. func_09F3F0 and
 *   func_09F450 return the center and the width of a box, and func_0A6170
 *   receives a sprite number and a position. What the sprite numbers in
 *   D_001CF6E8 and D_001CF6F0 show is not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0AB1B0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0AB1B0 */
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

extern int D_001CF6C0[];
extern u32 D_001CF6C8[];
extern float D_001CF6E0[];
extern int D_001CF6E8[];
extern int D_001CF6F0[];
extern u32 D_001CF710[];
extern u32 D_001CF718[];
extern Text D_002F8F90[];
extern Box D_002F9038[];
extern Box D_002F9078[];
extern Fade D_002F90A0[];

extern int func_0ABC48(int);
extern void func_09FBF0(int, int);
extern int func_0AA010(void);
extern void func_09FD88(void);
extern void func_0A0170(void);
extern void func_09FA10(u32);
extern int func_09F3F0(Box *);
extern int func_09F450(Box *);
extern int func_09F420(Box *);
extern void func_0A29D8(Box *, float, float);
extern void func_0A6170(int, int, int, int, float, float, u32, float, float);
extern void func_09FDA8(void);

static inline void DrawSprite(int sprite, int align, int x, int y, float scale_x, float scale_y, u32 color, float skew_x, float skew_y)
{
    func_0A6170(sprite, align, x, y, scale_x, scale_y, color, skew_x, skew_y);
}

void func_0AB1B0(int slot)
{
    Box saved;
    int offset;
    int half;

    func_09FBF0(slot, func_0ABC48(5));
    if (D_001CF6C0[slot] == 0)
        return;
    if (D_002F90A0[slot].state == -1)
        return;
    offset = func_0AA010();
    func_09FD88();
    func_0A0170();
    func_09FA10((D_001CF6C8[slot] & 0xFFFFFF) | ((D_001CF6C0[slot] * 2 - 1) << 24));
    saved = D_002F8F90[slot].box;
    half = (int)(D_001CF718[slot] * (1.0f - D_002F90A0[slot].height)) >> 1;
    D_002F8F90[slot].box.bottom += offset - half;
    D_002F8F90[slot].box.top += offset + half;
    if (D_001CF710[slot] == 0) {
        D_002F8F90[slot].box.left = func_09F3F0(&D_002F9078[slot]) - (func_09F450(&D_002F9078[slot]) >> 1) * D_002F90A0[slot].width;
        D_002F8F90[slot].box.right = func_09F3F0(&D_002F9078[slot]) + (func_09F450(&D_002F9078[slot]) >> 1) * D_002F90A0[slot].width;
        func_0A29D8(&D_002F8F90[slot].box, D_001CF6E0[slot], D_001CF6E0[slot]);
        DrawSprite(D_001CF6E8[slot], 1, D_002F8F90[slot].box.left, func_09F420(&D_002F9038[slot]) + offset, 1.0f, D_002F90A0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_001CF6F0[slot], 1, D_002F8F90[slot].box.right - 1, func_09F420(&D_002F9038[slot]) + offset, 1.0f, D_002F90A0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    } else {
        int center;
        int half_width;

        center = (short)func_09F3F0(&D_002F9078[slot]);
        half_width = ((D_001CF710[slot] >> 1) + 4) * D_002F90A0[slot].width;
        D_002F8F90[slot].box.left = center - half_width;
        D_002F8F90[slot].box.right = center + half_width;
        func_0A29D8(&D_002F8F90[slot].box, D_001CF6E0[slot], D_001CF6E0[slot]);
        DrawSprite(D_001CF6E8[slot], 1, D_002F8F90[slot].box.left, func_09F420(&D_002F9078[slot]) + offset, 1.0f, D_002F90A0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
        DrawSprite(D_001CF6F0[slot], 1, D_002F8F90[slot].box.right - 1, func_09F420(&D_002F9078[slot]) + offset, 1.0f, D_002F90A0[slot].height, 0xFFFFFFFF, 0.0f, 0.0f);
    }
    func_09FDA8();
    D_002F8F90[slot].box = saved;
}
