/* RAC5 role
 * Symbol: func_0AE950
 * Name: DrawGadgetSlotPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: medium
 * Behavior: Draws the gadget slot panel of one player. For slot kinds 2, 3,
 *   5 and 8 with an icon set in D_001CFBD8, it draws a clipped fill sprite and
 *   a framed bar scaled by the two ratios D_001CFCA0 and D_001CFCA8 when
 *   D_001CFCB0 is set, then the icon, and a count text when D_001CFBF0 is
 *   above zero.
 * Evidence: All state is read from arrays indexed by the argument, the
 *   extents come from func_09F3F0, func_09F420 and func_09F450, and the text
 *   is formatted with sprintf from D_001CFBE8 and D_001CFBF0. The exact
 *   meaning of the slot kinds and of the bar state 2 is unknown.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0AE950; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0AE950 */
struct Rect {
    int left, top, right, bottom;
};

struct GadgetSlot {
    unsigned int kind;
    char pad_04[0x14];
    unsigned int color;
    char pad_1c[0x1c];
};

extern struct GadgetSlot D_001CFC30[];
extern unsigned int D_001CFBD8[];
extern unsigned int D_001CFBE8[];
extern int D_001CFBF0[];
extern int D_001CFCB0[];
extern float D_001CFCA0[];
extern float D_001CFCA8[];
extern const char D_001E52E8[];

extern float *func_0ABC48(int);
extern void func_09FBF0(int, float *);
extern int func_0A5478(int, void *, float);
extern int func_09F3F0(void *);
extern int func_09F420(char *);
extern int func_09F450(int *);
extern void func_09FE98(unsigned short *);
extern void func_0A6170(int, int, int, int, float, float, float, unsigned int, float);
extern void func_0A37D8(short, short, short, short, short, short,
                        float, float, int, int, int, int, float);
extern void func_09FE18(void);
extern int func_0A53C8(unsigned int, int);
extern void func_0A5818(int, unsigned int, float);
extern void func_0A4248(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_09FA10(int);
extern void func_0A08C8(short, short, const char *, float, float);

static inline void DrawIcon(int id, int mode, int x, int y, unsigned int color, float scale)
{
    func_0A6170(id, mode, x, y, scale, scale, 0.0f, color, 0.0f);
}

void func_0AE950(int index)
{
    struct GadgetSlot *slot;
    struct Rect rect;
    char text[64];
    int count;

    func_09FBF0(index, func_0ABC48(0));
    slot = &D_001CFC30[index];
    switch (slot->kind) {
    case 2:
    case 3:
    case 5:
    case 8:
        break;
    default:
        return;
    }

    if (D_001CFBD8[index]) {
        if (D_001CFCB0[index]) {
            int center;
            int y;
            int width;
            int filled;

            func_0A5478(0x69, &rect, 0.0f);
            center = func_09F3F0(&rect);
            y = func_09F420((char *)&rect);
            width = func_09F450(&rect.left);
            filled = (int)((float)func_09F450(&rect.left) * D_001CFCA0[index]);
            rect.right = rect.left + filled;
            func_09FE98((unsigned short *)&rect);
            DrawIcon(0x49b, 1, center - width + filled, y, slot->color, 1.0f);

            func_0A5478(0x6a, &rect, 0.0f);
            func_0A37D8((short)(rect.left - 1), (short)(rect.top - 1),
                        (short)(rect.right + 1), (short)(rect.bottom + 1), 0, -3,
                        1.0f, 1.0f, 0xa0202020, 0xa0202020, 0xa0202020, 0xa0202020, 0.0f);
            func_0A37D8(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0.0f);
            if (D_001CFCB0[index] == 2) {
                func_0A37D8(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0.0f);
            } else {
                width = func_09F450(&rect.left);
                rect.right = rect.left + (int)((float)width * D_001CFCA8[index]);
                func_0A37D8(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff09a5d0, 0xff1c35ff, 0xff09a5d0, 0xff1c35ff, 0.0f);
            }
            func_09FE18();
        }
        func_0A53C8(0x49b, 0);
        func_0A5818(0x11, slot->color, 0.0f);
        func_0A53C8(0x49b, 1);
        func_0A4248(D_001CFBD8[index], 22, 18, 22, 22, slot->color);
        count = D_001CFBF0[index];
        if (count > 0) {
            sprintf(text, D_001E52E8, D_001CFBE8[index], count);
            func_09FA10(slot->color);
            func_0A08C8(52, 16, text, 0.75f, 0.75f);
        }
    }
    func_09FE18();
}
