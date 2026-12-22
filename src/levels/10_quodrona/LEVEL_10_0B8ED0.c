/* RAC5 role
 * Symbol: func_0B8ED0
 * Name: DrawGadgetSlotPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: medium
 * Behavior: Draws the gadget slot panel of one player. For slot kinds 2, 3,
 *   5 and 8 with an icon set in D_002057D8, it draws a clipped fill sprite and
 *   a framed bar scaled by the two ratios D_002058A0 and D_002058A8 when
 *   D_002058B0 is set, then the icon, and a count text when D_002057F0 is
 *   above zero.
 * Evidence: All state is read from arrays indexed by the argument, the
 *   extents come from func_0A9798, func_0A97C8 and func_0A97F8, and the text
 *   is formatted with sprintf from D_002057E8 and D_002057F0. The exact
 *   meaning of the slot kinds and of the bar state 2 is unknown.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0B8ED0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0B8ED0 */
struct Rect {
    int left, top, right, bottom;
};

struct GadgetSlot {
    unsigned int kind;
    char pad_04[0x14];
    unsigned int color;
    char pad_1c[0x1c];
};

extern struct GadgetSlot D_00205830[];
extern unsigned int D_002057D8[];
extern unsigned int D_002057E8[];
extern int D_002057F0[];
extern int D_002058B0[];
extern float D_002058A0[];
extern float D_002058A8[];
extern const char D_0021B0E8[];

extern float *func_0B6040(int);
extern void func_0A9F98(int, float *);
extern int func_0AF820(int, void *, float);
extern int func_0A9798(void *);
extern int func_0A97C8(char *);
extern int func_0A97F8(int *);
extern void func_0AA240(unsigned short *);
extern void func_0B0518(int, int, int, int, float, float, float, unsigned int, float);
extern void func_0ADB80(short, short, short, short, short, short,
                        float, float, int, int, int, int, float);
extern void func_0AA1C0(void);
extern int func_0AF770(unsigned int, int);
extern void func_0AFBC0(int, unsigned int, float);
extern void func_0AE5F0(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_0A9DB8(int);
extern void func_0AAC70(short, short, const char *, float, float);

static inline void DrawIcon(int id, int mode, int x, int y, unsigned int color, float scale)
{
    func_0B0518(id, mode, x, y, scale, scale, 0.0f, color, 0.0f);
}

void func_0B8ED0(int index)
{
    struct GadgetSlot *slot;
    struct Rect rect;
    char text[64];
    int count;

    func_0A9F98(index, func_0B6040(0));
    slot = &D_00205830[index];
    switch (slot->kind) {
    case 2:
    case 3:
    case 5:
    case 8:
        break;
    default:
        return;
    }

    if (D_002057D8[index]) {
        if (D_002058B0[index]) {
            int center;
            int y;
            int width;
            int filled;

            func_0AF820(0x69, &rect, 0.0f);
            center = func_0A9798(&rect);
            y = func_0A97C8((char *)&rect);
            width = func_0A97F8(&rect.left);
            filled = (int)((float)func_0A97F8(&rect.left) * D_002058A0[index]);
            rect.right = rect.left + filled;
            func_0AA240((unsigned short *)&rect);
            DrawIcon(0x49b, 1, center - width + filled, y, slot->color, 1.0f);

            func_0AF820(0x6a, &rect, 0.0f);
            func_0ADB80((short)(rect.left - 1), (short)(rect.top - 1),
                        (short)(rect.right + 1), (short)(rect.bottom + 1), 0, -3,
                        1.0f, 1.0f, 0xa0202020, 0xa0202020, 0xa0202020, 0xa0202020, 0.0f);
            func_0ADB80(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0.0f);
            if (D_002058B0[index] == 2) {
                func_0ADB80(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0.0f);
            } else {
                width = func_0A97F8(&rect.left);
                rect.right = rect.left + (int)((float)width * D_002058A8[index]);
                func_0ADB80(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff09a5d0, 0xff1c35ff, 0xff09a5d0, 0xff1c35ff, 0.0f);
            }
            func_0AA1C0();
        }
        func_0AF770(0x49b, 0);
        func_0AFBC0(0x11, slot->color, 0.0f);
        func_0AF770(0x49b, 1);
        func_0AE5F0(D_002057D8[index], 22, 18, 22, 22, slot->color);
        count = D_002057F0[index];
        if (count > 0) {
            sprintf(text, D_0021B0E8, D_002057E8[index], count);
            func_0A9DB8(slot->color);
            func_0AAC70(52, 16, text, 0.75f, 0.75f);
        }
    }
    func_0AA1C0();
}
