/* RAC5 role
 * Symbol: func_0A64A0
 * Name: DrawGadgetSlotPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: medium
 * Behavior: Draws the gadget slot panel of one player. For slot kinds 2, 3,
 *   5 and 8 with an icon set in D_001AB9D8, it draws a clipped fill sprite and
 *   a framed bar scaled by the two ratios D_001ABAA0 and D_001ABAA8 when
 *   D_001ABAB0 is set, then the icon, and a count text when D_001AB9F0 is
 *   above zero.
 * Evidence: All state is read from arrays indexed by the argument, the
 *   extents come from func_0965A0, func_0965D0 and func_096600, and the text
 *   is formatted with sprintf from D_001AB9E8 and D_001AB9F0. The exact
 *   meaning of the slot kinds and of the bar state 2 is unknown.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0A64A0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0A64A0 */
struct Rect {
    int left, top, right, bottom;
};

struct GadgetSlot {
    unsigned int kind;
    char pad_04[0x14];
    unsigned int color;
    char pad_1c[0x1c];
};

extern struct GadgetSlot D_001ABA30[];
extern unsigned int D_001AB9D8[];
extern unsigned int D_001AB9E8[];
extern int D_001AB9F0[];
extern int D_001ABAB0[];
extern float D_001ABAA0[];
extern float D_001ABAA8[];
extern const char D_001C8098[];

extern float *func_0A35C0(int);
extern void func_096DD0(int, float *);
extern int func_09C688(int, void *, float);
extern int func_0965A0(void *);
extern int func_0965D0(char *);
extern int func_096600(int *);
extern void func_0970A8(unsigned short *);
extern void func_09D380(int, int, int, int, float, float, float, unsigned int, float);
extern void func_09A9E8(short, short, short, short, short, short,
                        float, float, int, int, int, int, float);
extern void func_097028(void);
extern int func_09C5D8(unsigned int, int);
extern void func_09CA28(int, unsigned int, float);
extern void func_09B458(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_096BF0(int);
extern void func_097AD8(short, short, const char *, float, float);

static inline void DrawIcon(int id, int mode, int x, int y, unsigned int color, float scale)
{
    func_09D380(id, mode, x, y, scale, scale, 0.0f, color, 0.0f);
}

void func_0A64A0(int index)
{
    struct GadgetSlot *slot;
    struct Rect rect;
    char text[64];
    int count;

    func_096DD0(index, func_0A35C0(0));
    slot = &D_001ABA30[index];
    switch (slot->kind) {
    case 2:
    case 3:
    case 5:
    case 8:
        break;
    default:
        return;
    }

    if (D_001AB9D8[index]) {
        if (D_001ABAB0[index]) {
            int center;
            int y;
            int width;
            int filled;

            func_09C688(0x69, &rect, 0.0f);
            center = func_0965A0(&rect);
            y = func_0965D0((char *)&rect);
            width = func_096600(&rect.left);
            filled = (int)((float)func_096600(&rect.left) * D_001ABAA0[index]);
            rect.right = rect.left + filled;
            func_0970A8((unsigned short *)&rect);
            DrawIcon(0x49b, 1, center - width + filled, y, slot->color, 1.0f);

            func_09C688(0x6a, &rect, 0.0f);
            func_09A9E8((short)(rect.left - 1), (short)(rect.top - 1),
                        (short)(rect.right + 1), (short)(rect.bottom + 1), 0, -3,
                        1.0f, 1.0f, 0xa0202020, 0xa0202020, 0xa0202020, 0xa0202020, 0.0f);
            func_09A9E8(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0.0f);
            if (D_001ABAB0[index] == 2) {
                func_09A9E8(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0.0f);
            } else {
                width = func_096600(&rect.left);
                rect.right = rect.left + (int)((float)width * D_001ABAA8[index]);
                func_09A9E8(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff09a5d0, 0xff1c35ff, 0xff09a5d0, 0xff1c35ff, 0.0f);
            }
            func_097028();
        }
        func_09C5D8(0x49b, 0);
        func_09CA28(0x11, slot->color, 0.0f);
        func_09C5D8(0x49b, 1);
        func_09B458(D_001AB9D8[index], 22, 18, 22, 22, slot->color);
        count = D_001AB9F0[index];
        if (count > 0) {
            sprintf(text, D_001C8098, D_001AB9E8[index], count);
            func_096BF0(slot->color);
            func_097AD8(52, 16, text, 0.75f, 0.75f);
        }
    }
    func_097028();
}
