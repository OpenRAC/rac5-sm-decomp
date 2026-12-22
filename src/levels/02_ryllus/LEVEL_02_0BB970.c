/* RAC5 role
 * Symbol: func_0BB970
 * Name: DrawOverlaySlotText
 * Kind: descriptive
 * Subsystem: HUD / Overlay text
 * Confidence: medium
 * Behavior: Draws one overlay slot when its timer is not zero. It loads the
 *   reference rectangle, resizes it around its centre to the width of the slot
 *   text plus a margin, draws the box, the text centred in it and one marker
 *   at each end.
 * Evidence: func_0AEF90 and func_0AEFC0 return the horizontal and vertical
 *   centre of a rectangle, func_0B2DC0 draws a filled rectangle and
 *   func_0B10A0 receives a position and the text pointer. D_00211628 is
 *   counted down by another accepted function. The markers are the graphics
 *   0x4A9 and 0x4AA.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0BB970; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0BB970 */
typedef unsigned int u32;

extern int D_00211628[];
extern char *D_00211650[];
extern u32 D_00211660[];

extern void func_0AF790(int mode, float *offs);
extern int func_0B5018(unsigned int id, int *out, float value);
extern int func_0AEF90(int *rect);
extern void func_0B2DC0(short x, short y, short right, short bottom, u32 color);
extern void func_0AF5B0(u32 color);
extern void func_0B10A0(short x, short y, const char *text);
extern int func_0AEFC0(int *rect);
extern void func_0B5D10(int id, int a, int b, int c,
                        float x, float y, float z, u32 field, float w);

void func_0BB970(int idx)
{
    int buf[4];
    int center;
    u32 half;
    float one = 1.0f;

    if (D_00211628[idx] == 0) {
        return;
    }
    func_0AF790(idx, 0);
    func_0B5018(0x7F, buf, 0.0f);
    center = func_0AEF90(buf);
    half = D_00211660[idx] >> 1;
    buf[0] = center - half - 4;
    buf[1] -= 1;
    buf[2] = center + half + 4;
    buf[3] += 1;
    func_0B2DC0(buf[0], buf[1], buf[2], buf[3], 0x80404040);
    func_0AF5B0(0xFFFFFFFF);
    func_0B10A0(func_0AEF90(buf), buf[3] - 3, D_00211650[idx]);
    func_0B5D10(0x4A9, 1, buf[0], func_0AEFC0(buf), one, one, 0.0f, 0xFFFFFFFF, 0.0f);
    func_0B5D10(0x4AA, 1, buf[2], func_0AEFC0(buf), one, one, 0.0f, 0xFFFFFFFF, 0.0f);
}
