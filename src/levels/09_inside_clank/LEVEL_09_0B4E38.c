/* RAC5 role
 * Symbol: func_0B4E38
 * Name: DrawGadgetSlotPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: medium
 * Behavior: Draws the gadget slot panel of one player. For slot kinds 2, 3,
 *   5 and 8 with an icon set in D_001E65D8, it draws a clipped fill sprite and
 *   a framed bar scaled by the two ratios D_001E66A0 and D_001E66A8 when
 *   D_001E66B0 is set, then the icon, and a count text when D_001E65F0 is
 *   above zero.
 * Evidence: All state is read from arrays indexed by the argument, the
 *   extents come from func_0A5930, func_0A5960 and func_0A5990, and the text
 *   is formatted with sprintf from D_001E65E8 and D_001E65F0. The exact
 *   meaning of the slot kinds and of the bar state 2 is unknown.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0B4E38; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0B4E38 */
struct Rect {
    int left, top, right, bottom;
};

struct GadgetSlot {
    unsigned int kind;
    char pad_04[0x14];
    unsigned int color;
    char pad_1c[0x1c];
};

extern struct GadgetSlot D_001E6630[];
extern unsigned int D_001E65D8[];
extern unsigned int D_001E65E8[];
extern int D_001E65F0[];
extern int D_001E66B0[];
extern float D_001E66A0[];
extern float D_001E66A8[];
extern const char D_001FBD68[];

extern float *func_0B2118(int);
extern void func_0A6130(int, float *);
extern int func_0AB9B8(int, void *, float);
extern int func_0A5930(void *);
extern int func_0A5960(char *);
extern int func_0A5990(int *);
extern void func_0A63D8(unsigned short *);
extern void func_0AC6B0(int, int, int, int, float, float, float, unsigned int, float);
extern void func_0A9D18(short, short, short, short, short, short,
                        float, float, int, int, int, int, float);
extern void func_0A6358(void);
extern int func_0AB908(unsigned int, int);
extern void func_0ABD58(int, unsigned int, float);
extern void func_0AA788(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_0A5F50(int);
extern void func_0A6E08(short, short, const char *, float, float);

static inline void DrawIcon(int id, int mode, int x, int y, unsigned int color, float scale)
{
    func_0AC6B0(id, mode, x, y, scale, scale, 0.0f, color, 0.0f);
}

void func_0B4E38(int index)
{
    struct GadgetSlot *slot;
    struct Rect rect;
    char text[64];
    int count;

    func_0A6130(index, func_0B2118(0));
    slot = &D_001E6630[index];
    switch (slot->kind) {
    case 2:
    case 3:
    case 5:
    case 8:
        break;
    default:
        return;
    }

    if (D_001E65D8[index]) {
        if (D_001E66B0[index]) {
            int center;
            int y;
            int width;
            int filled;

            func_0AB9B8(0x69, &rect, 0.0f);
            center = func_0A5930(&rect);
            y = func_0A5960((char *)&rect);
            width = func_0A5990(&rect.left);
            filled = (int)((float)func_0A5990(&rect.left) * D_001E66A0[index]);
            rect.right = rect.left + filled;
            func_0A63D8((unsigned short *)&rect);
            DrawIcon(0x49b, 1, center - width + filled, y, slot->color, 1.0f);

            func_0AB9B8(0x6a, &rect, 0.0f);
            func_0A9D18((short)(rect.left - 1), (short)(rect.top - 1),
                        (short)(rect.right + 1), (short)(rect.bottom + 1), 0, -3,
                        1.0f, 1.0f, 0xa0202020, 0xa0202020, 0xa0202020, 0xa0202020, 0.0f);
            func_0A9D18(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0.0f);
            if (D_001E66B0[index] == 2) {
                func_0A9D18(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0.0f);
            } else {
                width = func_0A5990(&rect.left);
                rect.right = rect.left + (int)((float)width * D_001E66A8[index]);
                func_0A9D18(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff09a5d0, 0xff1c35ff, 0xff09a5d0, 0xff1c35ff, 0.0f);
            }
            func_0A6358();
        }
        func_0AB908(0x49b, 0);
        func_0ABD58(0x11, slot->color, 0.0f);
        func_0AB908(0x49b, 1);
        func_0AA788(D_001E65D8[index], 22, 18, 22, 22, slot->color);
        count = D_001E65F0[index];
        if (count > 0) {
            sprintf(text, D_001FBD68, D_001E65E8[index], count);
            func_0A5F50(slot->color);
            func_0A6E08(52, 16, text, 0.75f, 0.75f);
        }
    }
    func_0A6358();
}
