/* RAC5 role
 * Symbol: func_08E5D0
 * Name: DrawOverlaySlotText
 * Kind: descriptive
 * Subsystem: HUD / Overlay text
 * Confidence: medium
 * Behavior: Draws one overlay slot when its timer is not zero. It loads the
 *   reference rectangle, resizes it around its centre to the width of the slot
 *   text plus a margin, draws the box, the text centred in it and one marker
 *   at each end.
 * Evidence: func_081408 and func_081438 return the horizontal and vertical
 *   centre of a rectangle, func_085298 draws a filled rectangle and
 *   func_083578 receives a position and the text pointer. D_0010CDC8 is
 *   counted down by another accepted function. The markers are the graphics
 *   0x4A9 and 0x4AA.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x08E5D0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x08E5D0 */
typedef unsigned int u32;

extern int D_0010CDC8[];
extern char *D_0010CDF0[];
extern u32 D_0010CE00[];

extern void func_081C38(int mode, float *offs);
extern int func_0874F0(unsigned int id, int *out, float value);
extern int func_081408(int *rect);
extern void func_085298(short x, short y, short right, short bottom, u32 color);
extern void func_081A58(u32 color);
extern void func_083578(short x, short y, const char *text);
extern int func_081438(int *rect);
extern void func_0881E8(int id, int a, int b, int c,
                        float x, float y, float z, u32 field, float w);

void func_08E5D0(int idx)
{
    int buf[4];
    int center;
    u32 half;
    float one = 1.0f;

    if (D_0010CDC8[idx] == 0) {
        return;
    }
    func_081C38(idx, 0);
    func_0874F0(0x7F, buf, 0.0f);
    center = func_081408(buf);
    half = D_0010CE00[idx] >> 1;
    buf[0] = center - half - 4;
    buf[1] -= 1;
    buf[2] = center + half + 4;
    buf[3] += 1;
    func_085298(buf[0], buf[1], buf[2], buf[3], 0x80404040);
    func_081A58(0xFFFFFFFF);
    func_083578(func_081408(buf), buf[3] - 3, D_0010CDF0[idx]);
    func_0881E8(0x4A9, 1, buf[0], func_081438(buf), one, one, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0881E8(0x4AA, 1, buf[2], func_081438(buf), one, one, 0.0f, 0xFFFFFFFF, 0.0f);
}
