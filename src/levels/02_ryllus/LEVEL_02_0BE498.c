/* RAC5 role
 * Symbol: func_0BE498
 * Name: DrawGadgetSlotPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: medium
 * Behavior: Draws the gadget slot panel of one player. For slot kinds 2, 3,
 *   5 and 8 with an icon set in D_00211798, it draws a clipped fill sprite and
 *   a framed bar scaled by the two ratios D_00211860 and D_00211868 when
 *   D_00211870 is set, then the icon, and a count text when D_002117B0 is
 *   above zero.
 * Evidence: All state is read from arrays indexed by the argument, the
 *   extents come from func_0AEF90, func_0AEFC0 and func_0AEFF0, and the text
 *   is formatted with sprintf from D_002117A8 and D_002117B0. The exact
 *   meaning of the slot kinds and of the bar state 2 is unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0BE498; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0BE498 */
struct Rect {
    int left, top, right, bottom;
};

struct GadgetSlot {
    unsigned int kind;
    char pad_04[0x14];
    unsigned int color;
    char pad_1c[0x1c];
};

extern struct GadgetSlot D_002117F0[];
extern unsigned int D_00211798[];
extern unsigned int D_002117A8[];
extern int D_002117B0[];
extern int D_00211870[];
extern float D_00211860[];
extern float D_00211868[];
extern const char D_002270E8[];

extern float *func_0BB778(int);
extern void func_0AF790(int, float *);
extern int func_0B5018(int, void *, float);
extern int func_0AEF90(void *);
extern int func_0AEFC0(char *);
extern int func_0AEFF0(int *);
extern void func_0AFA38(unsigned short *);
extern void func_0B5D10(int, int, int, int, float, float, float, unsigned int, float);
extern void func_0B3378(short, short, short, short, short, short,
                        float, float, int, int, int, int, float);
extern void func_0AF9B8(void);
extern int func_0B4F68(unsigned int, int);
extern void func_0B53B8(int, unsigned int, float);
extern void func_0B3DE8(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_0AF5B0(int);
extern void func_0B0468(short, short, const char *, float, float);

static inline void DrawIcon(int id, int mode, int x, int y, unsigned int color, float scale)
{
    func_0B5D10(id, mode, x, y, scale, scale, 0.0f, color, 0.0f);
}

void func_0BE498(int index)
{
    struct GadgetSlot *slot;
    struct Rect rect;
    char text[64];
    int count;

    func_0AF790(index, func_0BB778(0));
    slot = &D_002117F0[index];
    switch (slot->kind) {
    case 2:
    case 3:
    case 5:
    case 8:
        break;
    default:
        return;
    }

    if (D_00211798[index]) {
        if (D_00211870[index]) {
            int center;
            int y;
            int width;
            int filled;

            func_0B5018(0x69, &rect, 0.0f);
            center = func_0AEF90(&rect);
            y = func_0AEFC0((char *)&rect);
            width = func_0AEFF0(&rect.left);
            filled = (int)((float)func_0AEFF0(&rect.left) * D_00211860[index]);
            rect.right = rect.left + filled;
            func_0AFA38((unsigned short *)&rect);
            DrawIcon(0x49b, 1, center - width + filled, y, slot->color, 1.0f);

            func_0B5018(0x6a, &rect, 0.0f);
            func_0B3378((short)(rect.left - 1), (short)(rect.top - 1),
                        (short)(rect.right + 1), (short)(rect.bottom + 1), 0, -3,
                        1.0f, 1.0f, 0xa0202020, 0xa0202020, 0xa0202020, 0xa0202020, 0.0f);
            func_0B3378(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0.0f);
            if (D_00211870[index] == 2) {
                func_0B3378(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0.0f);
            } else {
                width = func_0AEFF0(&rect.left);
                rect.right = rect.left + (int)((float)width * D_00211868[index]);
                func_0B3378(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff09a5d0, 0xff1c35ff, 0xff09a5d0, 0xff1c35ff, 0.0f);
            }
            func_0AF9B8();
        }
        func_0B4F68(0x49b, 0);
        func_0B53B8(0x11, slot->color, 0.0f);
        func_0B4F68(0x49b, 1);
        func_0B3DE8(D_00211798[index], 22, 18, 22, 22, slot->color);
        count = D_002117B0[index];
        if (count > 0) {
            sprintf(text, D_002270E8, D_002117A8[index], count);
            func_0AF5B0(slot->color);
            func_0B0468(52, 16, text, 0.75f, 0.75f);
        }
    }
    func_0AF9B8();
}
