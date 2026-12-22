/* RAC5 role
 * Symbol: func_0BFE38
 * Name: DrawOverlaySlotText
 * Kind: descriptive
 * Subsystem: HUD / Overlay text
 * Confidence: medium
 * Behavior: Draws one overlay slot when its timer is not zero. It loads the
 *   reference rectangle, resizes it around its centre to the width of the slot
 *   text plus a margin, draws the box, the text centred in it and one marker
 *   at each end.
 * Evidence: func_0B2F78 and func_0B2FA8 return the horizontal and vertical
 *   centre of a rectangle, func_0B6DE8 draws a filled rectangle and
 *   func_0B50C8 receives a position and the text pointer. D_00245528 is
 *   counted down by another accepted function. The markers are the graphics
 *   0x4A9 and 0x4AA.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0BFE38; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0BFE38 */
typedef unsigned int u32;

extern int D_00245528[];
extern char *D_00245550[];
extern u32 D_00245560[];

extern void func_0B37B8(int mode, float *offs);
extern int func_0B9040(unsigned int id, int *out, float value);
extern int func_0B2F78(int *rect);
extern void func_0B6DE8(short x, short y, short right, short bottom, u32 color);
extern void func_0B35D8(u32 color);
extern void func_0B50C8(short x, short y, const char *text);
extern int func_0B2FA8(int *rect);
extern void func_0B9D38(int id, int a, int b, int c,
                        float x, float y, float z, u32 field, float w);

void func_0BFE38(int idx)
{
    int buf[4];
    int center;
    u32 half;
    float one = 1.0f;

    if (D_00245528[idx] == 0) {
        return;
    }
    func_0B37B8(idx, 0);
    func_0B9040(0x7F, buf, 0.0f);
    center = func_0B2F78(buf);
    half = D_00245560[idx] >> 1;
    buf[0] = center - half - 4;
    buf[1] -= 1;
    buf[2] = center + half + 4;
    buf[3] += 1;
    func_0B6DE8(buf[0], buf[1], buf[2], buf[3], 0x80404040);
    func_0B35D8(0xFFFFFFFF);
    func_0B50C8(func_0B2F78(buf), buf[3] - 3, D_00245550[idx]);
    func_0B9D38(0x4A9, 1, buf[0], func_0B2FA8(buf), one, one, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0B9D38(0x4AA, 1, buf[2], func_0B2FA8(buf), one, one, 0.0f, 0xFFFFFFFF, 0.0f);
}
