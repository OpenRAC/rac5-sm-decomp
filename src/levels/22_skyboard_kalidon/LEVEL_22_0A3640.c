/* RAC5 role
 * Symbol: func_0A3640
 * Name: DrawOverlaySlotText
 * Kind: descriptive
 * Subsystem: HUD / Overlay text
 * Confidence: medium
 * Behavior: Draws one overlay slot when its timer is not zero. It loads the
 *   reference rectangle, resizes it around its centre to the width of the slot
 *   text plus a margin, draws the box, the text centred in it and one marker
 *   at each end.
 * Evidence: func_096C90 and func_096CC0 return the horizontal and vertical
 *   centre of a rectangle, func_09AAC0 draws a filled rectangle and
 *   func_098DA0 receives a position and the text pointer. D_0015B9E8 is
 *   counted down by another accepted function. The markers are the graphics
 *   0x4A9 and 0x4AA.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0A3640; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0A3640 */
typedef unsigned int u32;

extern int D_0015B9E8[];
extern char *D_0015BA10[];
extern u32 D_0015BA20[];

extern void func_097490(int mode, float *offs);
extern int func_09CD18(unsigned int id, int *out, float value);
extern int func_096C90(int *rect);
extern void func_09AAC0(short x, short y, short right, short bottom, u32 color);
extern void func_0972B0(u32 color);
extern void func_098DA0(short x, short y, const char *text);
extern int func_096CC0(int *rect);
extern void func_09DA10(int id, int a, int b, int c,
                        float x, float y, float z, u32 field, float w);

void func_0A3640(int idx)
{
    int buf[4];
    int center;
    u32 half;
    float one = 1.0f;

    if (D_0015B9E8[idx] == 0) {
        return;
    }
    func_097490(idx, 0);
    func_09CD18(0x7F, buf, 0.0f);
    center = func_096C90(buf);
    half = D_0015BA20[idx] >> 1;
    buf[0] = center - half - 4;
    buf[1] -= 1;
    buf[2] = center + half + 4;
    buf[3] += 1;
    func_09AAC0(buf[0], buf[1], buf[2], buf[3], 0x80404040);
    func_0972B0(0xFFFFFFFF);
    func_098DA0(func_096C90(buf), buf[3] - 3, D_0015BA10[idx]);
    func_09DA10(0x4A9, 1, buf[0], func_096CC0(buf), one, one, 0.0f, 0xFFFFFFFF, 0.0f);
    func_09DA10(0x4AA, 1, buf[2], func_096CC0(buf), one, one, 0.0f, 0xFFFFFFFF, 0.0f);
}
