/* RAC5 role
 * Symbol: func_095600
 * Name: DrawOverlaySlotText
 * Kind: descriptive
 * Subsystem: HUD / Overlay text
 * Confidence: medium
 * Behavior: Draws one overlay slot when its timer is not zero. It loads the
 *   reference rectangle, resizes it around its centre to the width of the slot
 *   text plus a margin, draws the box, the text centred in it and one marker
 *   at each end.
 * Evidence: func_088F48 and func_088F78 return the horizontal and vertical
 *   centre of a rectangle, func_08CD78 draws a filled rectangle and
 *   func_08B058 receives a position and the text pointer. D_001512E8 is
 *   counted down by another accepted function. The markers are the graphics
 *   0x4A9 and 0x4AA.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x095600; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x095600 */
typedef unsigned int u32;

extern int D_001512E8[];
extern char *D_00151310[];
extern u32 D_00151320[];

extern void func_089748(int mode, float *offs);
extern int func_08EFD0(unsigned int id, int *out, float value);
extern int func_088F48(int *rect);
extern void func_08CD78(short x, short y, short right, short bottom, u32 color);
extern void func_089568(u32 color);
extern void func_08B058(short x, short y, const char *text);
extern int func_088F78(int *rect);
extern void func_08FCC8(int id, int a, int b, int c,
                        float x, float y, float z, u32 field, float w);

void func_095600(int idx)
{
    int buf[4];
    int center;
    u32 half;
    float one = 1.0f;

    if (D_001512E8[idx] == 0) {
        return;
    }
    func_089748(idx, 0);
    func_08EFD0(0x7F, buf, 0.0f);
    center = func_088F48(buf);
    half = D_00151320[idx] >> 1;
    buf[0] = center - half - 4;
    buf[1] -= 1;
    buf[2] = center + half + 4;
    buf[3] += 1;
    func_08CD78(buf[0], buf[1], buf[2], buf[3], 0x80404040);
    func_089568(0xFFFFFFFF);
    func_08B058(func_088F48(buf), buf[3] - 3, D_00151310[idx]);
    func_08FCC8(0x4A9, 1, buf[0], func_088F78(buf), one, one, 0.0f, 0xFFFFFFFF, 0.0f);
    func_08FCC8(0x4AA, 1, buf[2], func_088F78(buf), one, one, 0.0f, 0xFFFFFFFF, 0.0f);
}
