/* RAC5 role
 * Symbol: func_0A60D8
 * Name: DrawGadgetSlotPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: medium
 * Behavior: Draws the gadget slot panel of one player. For slot kinds 2, 3,
 *   5 and 8 with an icon set in D_0015BB58, it draws a clipped fill sprite and
 *   a framed bar scaled by the two ratios D_0015BC20 and D_0015BC28 when
 *   D_0015BC30 is set, then the icon, and a count text when D_0015BB70 is
 *   above zero.
 * Evidence: All state is read from arrays indexed by the argument, the
 *   extents come from func_096C90, func_096CC0 and func_096CF0, and the text
 *   is formatted with sprintf from D_0015BB68 and D_0015BB70. The exact
 *   meaning of the slot kinds and of the bar state 2 is unknown.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0A60D8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0A60D8 */
struct Rect {
    int left, top, right, bottom;
};

struct GadgetSlot {
    unsigned int kind;
    char pad_04[0x14];
    unsigned int color;
    char pad_1c[0x1c];
};

extern struct GadgetSlot D_0015BBB0[];
extern unsigned int D_0015BB58[];
extern unsigned int D_0015BB68[];
extern int D_0015BB70[];
extern int D_0015BC30[];
extern float D_0015BC20[];
extern float D_0015BC28[];
extern const char D_0016F5E8[];

extern float *func_0A3460(int);
extern void func_097490(int, float *);
extern int func_09CD18(int, void *, float);
extern int func_096C90(void *);
extern int func_096CC0(char *);
extern int func_096CF0(int *);
extern void func_097738(unsigned short *);
extern void func_09DA10(int, int, int, int, float, float, float, unsigned int, float);
extern void func_09B078(short, short, short, short, short, short,
                        float, float, int, int, int, int, float);
extern void func_0976B8(void);
extern int func_09CC68(unsigned int, int);
extern void func_09D0B8(int, unsigned int, float);
extern void func_09BAE8(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_0972B0(int);
extern void func_098168(short, short, const char *, float, float);

static inline void DrawIcon(int id, int mode, int x, int y, unsigned int color, float scale)
{
    func_09DA10(id, mode, x, y, scale, scale, 0.0f, color, 0.0f);
}

void func_0A60D8(int index)
{
    struct GadgetSlot *slot;
    struct Rect rect;
    char text[64];
    int count;

    func_097490(index, func_0A3460(0));
    slot = &D_0015BBB0[index];
    switch (slot->kind) {
    case 2:
    case 3:
    case 5:
    case 8:
        break;
    default:
        return;
    }

    if (D_0015BB58[index]) {
        if (D_0015BC30[index]) {
            int center;
            int y;
            int width;
            int filled;

            func_09CD18(0x69, &rect, 0.0f);
            center = func_096C90(&rect);
            y = func_096CC0((char *)&rect);
            width = func_096CF0(&rect.left);
            filled = (int)((float)func_096CF0(&rect.left) * D_0015BC20[index]);
            rect.right = rect.left + filled;
            func_097738((unsigned short *)&rect);
            DrawIcon(0x49b, 1, center - width + filled, y, slot->color, 1.0f);

            func_09CD18(0x6a, &rect, 0.0f);
            func_09B078((short)(rect.left - 1), (short)(rect.top - 1),
                        (short)(rect.right + 1), (short)(rect.bottom + 1), 0, -3,
                        1.0f, 1.0f, 0xa0202020, 0xa0202020, 0xa0202020, 0xa0202020, 0.0f);
            func_09B078(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0.0f);
            if (D_0015BC30[index] == 2) {
                func_09B078(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0.0f);
            } else {
                width = func_096CF0(&rect.left);
                rect.right = rect.left + (int)((float)width * D_0015BC28[index]);
                func_09B078(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff09a5d0, 0xff1c35ff, 0xff09a5d0, 0xff1c35ff, 0.0f);
            }
            func_0976B8();
        }
        func_09CC68(0x49b, 0);
        func_09D0B8(0x11, slot->color, 0.0f);
        func_09CC68(0x49b, 1);
        func_09BAE8(D_0015BB58[index], 22, 18, 22, 22, slot->color);
        count = D_0015BB70[index];
        if (count > 0) {
            sprintf(text, D_0016F5E8, D_0015BB68[index], count);
            func_0972B0(slot->color);
            func_098168(52, 16, text, 0.75f, 0.75f);
        }
    }
    func_0976B8();
}
