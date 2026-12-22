/* RAC5 role
 * Symbol: func_0A3438
 * Name: DrawOverlaySlotText
 * Kind: descriptive
 * Subsystem: HUD / Overlay text
 * Confidence: medium
 * Behavior: Draws one overlay slot when its timer is not zero. It loads the
 *   reference rectangle, resizes it around its centre to the width of the slot
 *   text plus a margin, draws the box, the text centred in it and one marker
 *   at each end.
 * Evidence: func_096208 and func_096238 return the horizontal and vertical
 *   centre of a rectangle, func_09A098 draws a filled rectangle and
 *   func_098378 receives a position and the text pointer. D_0019DCE8 is
 *   counted down by another accepted function. The markers are the graphics
 *   0x4A9 and 0x4AA.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0A3438; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0A3438 */
typedef unsigned int u32;

extern int D_0019DCE8[];
extern char *D_0019DD10[];
extern u32 D_0019DD20[];

extern void func_096A38(int mode, float *offs);
extern int func_09C2F0(unsigned int id, int *out, float value);
extern int func_096208(int *rect);
extern void func_09A098(short x, short y, short right, short bottom, u32 color);
extern void func_096858(u32 color);
extern void func_098378(short x, short y, const char *text);
extern int func_096238(int *rect);
extern void func_09CFE8(int id, int a, int b, int c,
                        float x, float y, float z, u32 field, float w);

void func_0A3438(int idx)
{
    int buf[4];
    int center;
    u32 half;
    float one = 1.0f;

    if (D_0019DCE8[idx] == 0) {
        return;
    }
    func_096A38(idx, 0);
    func_09C2F0(0x7F, buf, 0.0f);
    center = func_096208(buf);
    half = D_0019DD20[idx] >> 1;
    buf[0] = center - half - 4;
    buf[1] -= 1;
    buf[2] = center + half + 4;
    buf[3] += 1;
    func_09A098(buf[0], buf[1], buf[2], buf[3], 0x80404040);
    func_096858(0xFFFFFFFF);
    func_098378(func_096208(buf), buf[3] - 3, D_0019DD10[idx]);
    func_09CFE8(0x4A9, 1, buf[0], func_096238(buf), one, one, 0.0f, 0xFFFFFFFF, 0.0f);
    func_09CFE8(0x4AA, 1, buf[2], func_096238(buf), one, one, 0.0f, 0xFFFFFFFF, 0.0f);
}
