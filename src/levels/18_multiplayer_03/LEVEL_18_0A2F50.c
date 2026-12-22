/* RAC5 role
 * Symbol: func_0A2F50
 * Name: DrawOverlaySlotText
 * Kind: descriptive
 * Subsystem: HUD / Overlay text
 * Confidence: medium
 * Behavior: Draws one overlay slot when its timer is not zero. It loads the
 *   reference rectangle, resizes it around its centre to the width of the slot
 *   text plus a margin, draws the box, the text centred in it and one marker
 *   at each end.
 * Evidence: func_095D20 and func_095D50 return the horizontal and vertical
 *   centre of a rectangle, func_099BB0 draws a filled rectangle and
 *   func_097E90 receives a position and the text pointer. D_001ABB68 is
 *   counted down by another accepted function. The markers are the graphics
 *   0x4A9 and 0x4AA.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0A2F50; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0A2F50 */
typedef unsigned int u32;

extern int D_001ABB68[];
extern char *D_001ABB90[];
extern u32 D_001ABBA0[];

extern void func_096550(int mode, float *offs);
extern int func_09BE08(unsigned int id, int *out, float value);
extern int func_095D20(int *rect);
extern void func_099BB0(short x, short y, short right, short bottom, u32 color);
extern void func_096370(u32 color);
extern void func_097E90(short x, short y, const char *text);
extern int func_095D50(int *rect);
extern void func_09CB00(int id, int a, int b, int c,
                        float x, float y, float z, u32 field, float w);

void func_0A2F50(int idx)
{
    int buf[4];
    int center;
    u32 half;
    float one = 1.0f;

    if (D_001ABB68[idx] == 0) {
        return;
    }
    func_096550(idx, 0);
    func_09BE08(0x7F, buf, 0.0f);
    center = func_095D20(buf);
    half = D_001ABBA0[idx] >> 1;
    buf[0] = center - half - 4;
    buf[1] -= 1;
    buf[2] = center + half + 4;
    buf[3] += 1;
    func_099BB0(buf[0], buf[1], buf[2], buf[3], 0x80404040);
    func_096370(0xFFFFFFFF);
    func_097E90(func_095D20(buf), buf[3] - 3, D_001ABB90[idx]);
    func_09CB00(0x4A9, 1, buf[0], func_095D50(buf), one, one, 0.0f, 0xFFFFFFFF, 0.0f);
    func_09CB00(0x4AA, 1, buf[2], func_095D50(buf), one, one, 0.0f, 0xFFFFFFFF, 0.0f);
}
