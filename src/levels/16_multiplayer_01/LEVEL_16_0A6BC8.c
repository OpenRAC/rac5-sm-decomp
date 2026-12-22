/* RAC5 role
 * Symbol: func_0A6BC8
 * Name: DrawGadgetSlotPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: medium
 * Behavior: Draws the gadget slot panel of one player. For slot kinds 2, 3,
 *   5 and 8 with an icon set in D_001AA858, it draws a clipped fill sprite and
 *   a framed bar scaled by the two ratios D_001AA920 and D_001AA928 when
 *   D_001AA930 is set, then the icon, and a count text when D_001AA870 is
 *   above zero.
 * Evidence: All state is read from arrays indexed by the argument, the
 *   extents come from func_096D10, func_096D40 and func_096D70, and the text
 *   is formatted with sprintf from D_001AA868 and D_001AA870. The exact
 *   meaning of the slot kinds and of the bar state 2 is unknown.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0A6BC8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0A6BC8 */
struct Rect {
    int left, top, right, bottom;
};

struct GadgetSlot {
    unsigned int kind;
    char pad_04[0x14];
    unsigned int color;
    char pad_1c[0x1c];
};

extern struct GadgetSlot D_001AA8B0[];
extern unsigned int D_001AA858[];
extern unsigned int D_001AA868[];
extern int D_001AA870[];
extern int D_001AA930[];
extern float D_001AA920[];
extern float D_001AA928[];
extern const char D_001C6E98[];

extern float *func_0A3D48(int);
extern void func_097540(int, float *);
extern int func_09CDF8(int, void *, float);
extern int func_096D10(void *);
extern int func_096D40(char *);
extern int func_096D70(int *);
extern void func_097818(unsigned short *);
extern void func_09DAF0(int, int, int, int, float, float, float, unsigned int, float);
extern void func_09B158(short, short, short, short, short, short,
                        float, float, int, int, int, int, float);
extern void func_097798(void);
extern int func_09CD48(unsigned int, int);
extern void func_09D198(int, unsigned int, float);
extern void func_09BBC8(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_097360(int);
extern void func_098248(short, short, const char *, float, float);

static inline void DrawIcon(int id, int mode, int x, int y, unsigned int color, float scale)
{
    func_09DAF0(id, mode, x, y, scale, scale, 0.0f, color, 0.0f);
}

void func_0A6BC8(int index)
{
    struct GadgetSlot *slot;
    struct Rect rect;
    char text[64];
    int count;

    func_097540(index, func_0A3D48(0));
    slot = &D_001AA8B0[index];
    switch (slot->kind) {
    case 2:
    case 3:
    case 5:
    case 8:
        break;
    default:
        return;
    }

    if (D_001AA858[index]) {
        if (D_001AA930[index]) {
            int center;
            int y;
            int width;
            int filled;

            func_09CDF8(0x69, &rect, 0.0f);
            center = func_096D10(&rect);
            y = func_096D40((char *)&rect);
            width = func_096D70(&rect.left);
            filled = (int)((float)func_096D70(&rect.left) * D_001AA920[index]);
            rect.right = rect.left + filled;
            func_097818((unsigned short *)&rect);
            DrawIcon(0x49b, 1, center - width + filled, y, slot->color, 1.0f);

            func_09CDF8(0x6a, &rect, 0.0f);
            func_09B158((short)(rect.left - 1), (short)(rect.top - 1),
                        (short)(rect.right + 1), (short)(rect.bottom + 1), 0, -3,
                        1.0f, 1.0f, 0xa0202020, 0xa0202020, 0xa0202020, 0xa0202020, 0.0f);
            func_09B158(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0.0f);
            if (D_001AA930[index] == 2) {
                func_09B158(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0.0f);
            } else {
                width = func_096D70(&rect.left);
                rect.right = rect.left + (int)((float)width * D_001AA928[index]);
                func_09B158(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff09a5d0, 0xff1c35ff, 0xff09a5d0, 0xff1c35ff, 0.0f);
            }
            func_097798();
        }
        func_09CD48(0x49b, 0);
        func_09D198(0x11, slot->color, 0.0f);
        func_09CD48(0x49b, 1);
        func_09BBC8(D_001AA858[index], 22, 18, 22, 22, slot->color);
        count = D_001AA870[index];
        if (count > 0) {
            sprintf(text, D_001C6E98, D_001AA868[index], count);
            func_097360(slot->color);
            func_098248(52, 16, text, 0.75f, 0.75f);
        }
    }
    func_097798();
}
