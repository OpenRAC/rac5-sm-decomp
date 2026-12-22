/* RAC5 role
 * Symbol: func_0A3F58
 * Name: DrawOverlaySlotText
 * Kind: descriptive
 * Subsystem: HUD / Overlay text
 * Confidence: medium
 * Behavior: Draws one overlay slot when its timer is not zero. It loads the
 *   reference rectangle, resizes it around its centre to the width of the slot
 *   text plus a margin, draws the box, the text centred in it and one marker
 *   at each end.
 * Evidence: func_096D10 and func_096D40 return the horizontal and vertical
 *   centre of a rectangle, func_09ABA0 draws a filled rectangle and
 *   func_098E80 receives a position and the text pointer. D_001AA6E8 is
 *   counted down by another accepted function. The markers are the graphics
 *   0x4A9 and 0x4AA.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0A3F58; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0A3F58 */
typedef unsigned int u32;

extern int D_001AA6E8[];
extern char *D_001AA710[];
extern u32 D_001AA720[];

extern void func_097540(int mode, float *offs);
extern int func_09CDF8(unsigned int id, int *out, float value);
extern int func_096D10(int *rect);
extern void func_09ABA0(short x, short y, short right, short bottom, u32 color);
extern void func_097360(u32 color);
extern void func_098E80(short x, short y, const char *text);
extern int func_096D40(int *rect);
extern void func_09DAF0(int id, int a, int b, int c,
                        float x, float y, float z, u32 field, float w);

void func_0A3F58(int idx)
{
    int buf[4];
    int center;
    u32 half;
    float one = 1.0f;

    if (D_001AA6E8[idx] == 0) {
        return;
    }
    func_097540(idx, 0);
    func_09CDF8(0x7F, buf, 0.0f);
    center = func_096D10(buf);
    half = D_001AA720[idx] >> 1;
    buf[0] = center - half - 4;
    buf[1] -= 1;
    buf[2] = center + half + 4;
    buf[3] += 1;
    func_09ABA0(buf[0], buf[1], buf[2], buf[3], 0x80404040);
    func_097360(0xFFFFFFFF);
    func_098E80(func_096D10(buf), buf[3] - 3, D_001AA710[idx]);
    func_09DAF0(0x4A9, 1, buf[0], func_096D40(buf), one, one, 0.0f, 0xFFFFFFFF, 0.0f);
    func_09DAF0(0x4AA, 1, buf[2], func_096D40(buf), one, one, 0.0f, 0xFFFFFFFF, 0.0f);
}
