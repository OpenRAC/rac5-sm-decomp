/* RAC5 role
 * Symbol: func_0B6238
 * Name: DrawOverlaySlotText
 * Kind: descriptive
 * Subsystem: HUD / Overlay text
 * Confidence: medium
 * Behavior: Draws one overlay slot when its timer is not zero. It loads the
 *   reference rectangle, resizes it around its centre to the width of the slot
 *   text plus a margin, draws the box, the text centred in it and one marker
 *   at each end.
 * Evidence: func_0A9798 and func_0A97C8 return the horizontal and vertical
 *   centre of a rectangle, func_0AD5C8 draws a filled rectangle and
 *   func_0AB8A8 receives a position and the text pointer. D_00205668 is
 *   counted down by another accepted function. The markers are the graphics
 *   0x4A9 and 0x4AA.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0B6238; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0B6238 */
typedef unsigned int u32;

extern int D_00205668[];
extern char *D_00205690[];
extern u32 D_002056A0[];

extern void func_0A9F98(int mode, float *offs);
extern int func_0AF820(unsigned int id, int *out, float value);
extern int func_0A9798(int *rect);
extern void func_0AD5C8(short x, short y, short right, short bottom, u32 color);
extern void func_0A9DB8(u32 color);
extern void func_0AB8A8(short x, short y, const char *text);
extern int func_0A97C8(int *rect);
extern void func_0B0518(int id, int a, int b, int c,
                        float x, float y, float z, u32 field, float w);

void func_0B6238(int idx)
{
    int buf[4];
    int center;
    u32 half;
    float one = 1.0f;

    if (D_00205668[idx] == 0) {
        return;
    }
    func_0A9F98(idx, 0);
    func_0AF820(0x7F, buf, 0.0f);
    center = func_0A9798(buf);
    half = D_002056A0[idx] >> 1;
    buf[0] = center - half - 4;
    buf[1] -= 1;
    buf[2] = center + half + 4;
    buf[3] += 1;
    func_0AD5C8(buf[0], buf[1], buf[2], buf[3], 0x80404040);
    func_0A9DB8(0xFFFFFFFF);
    func_0AB8A8(func_0A9798(buf), buf[3] - 3, D_00205690[idx]);
    func_0B0518(0x4A9, 1, buf[0], func_0A97C8(buf), one, one, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0B0518(0x4AA, 1, buf[2], func_0A97C8(buf), one, one, 0.0f, 0xFFFFFFFF, 0.0f);
}
