/* RAC5 role
 * Symbol: func_0ABE28
 * Name: DrawOverlaySlotText
 * Kind: descriptive
 * Subsystem: HUD / Overlay text
 * Confidence: medium
 * Behavior: Draws one overlay slot when its timer is not zero. It loads the
 *   reference rectangle, resizes it around its centre to the width of the slot
 *   text plus a margin, draws the box, the text centred in it and one marker
 *   at each end.
 * Evidence: func_09F3F0 and func_09F420 return the horizontal and vertical
 *   centre of a rectangle, func_0A3220 draws a filled rectangle and
 *   func_0A1500 receives a position and the text pointer. D_001CFA68 is
 *   counted down by another accepted function. The markers are the graphics
 *   0x4A9 and 0x4AA.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0ABE28; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0ABE28 */
typedef unsigned int u32;

extern int D_001CFA68[];
extern char *D_001CFA90[];
extern u32 D_001CFAA0[];

extern void func_09FBF0(int mode, float *offs);
extern int func_0A5478(unsigned int id, int *out, float value);
extern int func_09F3F0(int *rect);
extern void func_0A3220(short x, short y, short right, short bottom, u32 color);
extern void func_09FA10(u32 color);
extern void func_0A1500(short x, short y, const char *text);
extern int func_09F420(int *rect);
extern void func_0A6170(int id, int a, int b, int c,
                        float x, float y, float z, u32 field, float w);

void func_0ABE28(int idx)
{
    int buf[4];
    int center;
    u32 half;
    float one = 1.0f;

    if (D_001CFA68[idx] == 0) {
        return;
    }
    func_09FBF0(idx, 0);
    func_0A5478(0x7F, buf, 0.0f);
    center = func_09F3F0(buf);
    half = D_001CFAA0[idx] >> 1;
    buf[0] = center - half - 4;
    buf[1] -= 1;
    buf[2] = center + half + 4;
    buf[3] += 1;
    func_0A3220(buf[0], buf[1], buf[2], buf[3], 0x80404040);
    func_09FA10(0xFFFFFFFF);
    func_0A1500(func_09F3F0(buf), buf[3] - 3, D_001CFA90[idx]);
    func_0A6170(0x4A9, 1, buf[0], func_09F420(buf), one, one, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0A6170(0x4AA, 1, buf[2], func_09F420(buf), one, one, 0.0f, 0xFFFFFFFF, 0.0f);
}
