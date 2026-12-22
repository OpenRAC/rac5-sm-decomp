/* RAC5 role
 * Symbol: func_0BA750
 * Name: DrawOverlaySlotText
 * Kind: descriptive
 * Subsystem: HUD / Overlay text
 * Confidence: medium
 * Behavior: Draws one overlay slot when its timer is not zero. It loads the
 *   reference rectangle, resizes it around its centre to the width of the slot
 *   text plus a margin, draws the box, the text centred in it and one marker
 *   at each end.
 * Evidence: func_0AD890 and func_0AD8C0 return the horizontal and vertical
 *   centre of a rectangle, func_0B1700 draws a filled rectangle and
 *   func_0AF9E0 receives a position and the text pointer. D_00215B28 is
 *   counted down by another accepted function. The markers are the graphics
 *   0x4A9 and 0x4AA.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0BA750; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0BA750 */
typedef unsigned int u32;

extern int D_00215B28[];
extern char *D_00215B50[];
extern u32 D_00215B60[];

extern void func_0AE0D0(int mode, float *offs);
extern int func_0B3958(unsigned int id, int *out, float value);
extern int func_0AD890(int *rect);
extern void func_0B1700(short x, short y, short right, short bottom, u32 color);
extern void func_0ADEF0(u32 color);
extern void func_0AF9E0(short x, short y, const char *text);
extern int func_0AD8C0(int *rect);
extern void func_0B4650(int id, int a, int b, int c,
                        float x, float y, float z, u32 field, float w);

void func_0BA750(int idx)
{
    int buf[4];
    int center;
    u32 half;
    float one = 1.0f;

    if (D_00215B28[idx] == 0) {
        return;
    }
    func_0AE0D0(idx, 0);
    func_0B3958(0x7F, buf, 0.0f);
    center = func_0AD890(buf);
    half = D_00215B60[idx] >> 1;
    buf[0] = center - half - 4;
    buf[1] -= 1;
    buf[2] = center + half + 4;
    buf[3] += 1;
    func_0B1700(buf[0], buf[1], buf[2], buf[3], 0x80404040);
    func_0ADEF0(0xFFFFFFFF);
    func_0AF9E0(func_0AD890(buf), buf[3] - 3, D_00215B50[idx]);
    func_0B4650(0x4A9, 1, buf[0], func_0AD8C0(buf), one, one, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0B4650(0x4AA, 1, buf[2], func_0AD8C0(buf), one, one, 0.0f, 0xFFFFFFFF, 0.0f);
}
