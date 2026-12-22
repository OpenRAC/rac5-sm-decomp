/* RAC5 role
 * Symbol: func_0A5BA0
 * Name: DrawGadgetSlotPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: medium
 * Behavior: Draws the gadget slot panel of one player. For slot kinds 2, 3,
 *   5 and 8 with an icon set in D_001ABCD8, it draws a clipped fill sprite and
 *   a framed bar scaled by the two ratios D_001ABDA0 and D_001ABDA8 when
 *   D_001ABDB0 is set, then the icon, and a count text when D_001ABCF0 is
 *   above zero.
 * Evidence: All state is read from arrays indexed by the argument, the
 *   extents come from func_095D20, func_095D50 and func_095D80, and the text
 *   is formatted with sprintf from D_001ABCE8 and D_001ABCF0. The exact
 *   meaning of the slot kinds and of the bar state 2 is unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0A5BA0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0A5BA0 */
struct Rect {
    int left, top, right, bottom;
};

struct GadgetSlot {
    unsigned int kind;
    char pad_04[0x14];
    unsigned int color;
    char pad_1c[0x1c];
};

extern struct GadgetSlot D_001ABD30[];
extern unsigned int D_001ABCD8[];
extern unsigned int D_001ABCE8[];
extern int D_001ABCF0[];
extern int D_001ABDB0[];
extern float D_001ABDA0[];
extern float D_001ABDA8[];
extern const char D_001C8418[];

extern float *func_0A2D40(int);
extern void func_096550(int, float *);
extern int func_09BE08(int, void *, float);
extern int func_095D20(void *);
extern int func_095D50(char *);
extern int func_095D80(int *);
extern void func_096828(unsigned short *);
extern void func_09CB00(int, int, int, int, float, float, float, unsigned int, float);
extern void func_09A168(short, short, short, short, short, short,
                        float, float, int, int, int, int, float);
extern void func_0967A8(void);
extern int func_09BD58(unsigned int, int);
extern void func_09C1A8(int, unsigned int, float);
extern void func_09ABD8(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_096370(int);
extern void func_097258(short, short, const char *, float, float);

static inline void DrawIcon(int id, int mode, int x, int y, unsigned int color, float scale)
{
    func_09CB00(id, mode, x, y, scale, scale, 0.0f, color, 0.0f);
}

void func_0A5BA0(int index)
{
    struct GadgetSlot *slot;
    struct Rect rect;
    char text[64];
    int count;

    func_096550(index, func_0A2D40(0));
    slot = &D_001ABD30[index];
    switch (slot->kind) {
    case 2:
    case 3:
    case 5:
    case 8:
        break;
    default:
        return;
    }

    if (D_001ABCD8[index]) {
        if (D_001ABDB0[index]) {
            int center;
            int y;
            int width;
            int filled;

            func_09BE08(0x69, &rect, 0.0f);
            center = func_095D20(&rect);
            y = func_095D50((char *)&rect);
            width = func_095D80(&rect.left);
            filled = (int)((float)func_095D80(&rect.left) * D_001ABDA0[index]);
            rect.right = rect.left + filled;
            func_096828((unsigned short *)&rect);
            DrawIcon(0x49b, 1, center - width + filled, y, slot->color, 1.0f);

            func_09BE08(0x6a, &rect, 0.0f);
            func_09A168((short)(rect.left - 1), (short)(rect.top - 1),
                        (short)(rect.right + 1), (short)(rect.bottom + 1), 0, -3,
                        1.0f, 1.0f, 0xa0202020, 0xa0202020, 0xa0202020, 0xa0202020, 0.0f);
            func_09A168(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0.0f);
            if (D_001ABDB0[index] == 2) {
                func_09A168(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0.0f);
            } else {
                width = func_095D80(&rect.left);
                rect.right = rect.left + (int)((float)width * D_001ABDA8[index]);
                func_09A168(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff09a5d0, 0xff1c35ff, 0xff09a5d0, 0xff1c35ff, 0.0f);
            }
            func_0967A8();
        }
        func_09BD58(0x49b, 0);
        func_09C1A8(0x11, slot->color, 0.0f);
        func_09BD58(0x49b, 1);
        func_09ABD8(D_001ABCD8[index], 22, 18, 22, 22, slot->color);
        count = D_001ABCF0[index];
        if (count > 0) {
            sprintf(text, D_001C8418, D_001ABCE8[index], count);
            func_096370(slot->color);
            func_097258(52, 16, text, 0.75f, 0.75f);
        }
    }
    func_0967A8();
}
