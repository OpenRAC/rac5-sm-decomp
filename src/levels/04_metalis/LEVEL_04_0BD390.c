/* RAC5 role
 * Symbol: func_0BD390
 * Name: DrawGadgetSlotPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: medium
 * Behavior: Draws the gadget slot panel of one player. For slot kinds 2, 3,
 *   5 and 8 with an icon set in D_00215C98, it draws a clipped fill sprite and
 *   a framed bar scaled by the two ratios D_00215D60 and D_00215D68 when
 *   D_00215D70 is set, then the icon, and a count text when D_00215CB0 is
 *   above zero.
 * Evidence: All state is read from arrays indexed by the argument, the
 *   extents come from func_0AD890, func_0AD8C0 and func_0AD8F0, and the text
 *   is formatted with sprintf from D_00215CA8 and D_00215CB0. The exact
 *   meaning of the slot kinds and of the bar state 2 is unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0BD390; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0BD390 */
struct Rect {
    int left, top, right, bottom;
};

struct GadgetSlot {
    unsigned int kind;
    char pad_04[0x14];
    unsigned int color;
    char pad_1c[0x1c];
};

extern struct GadgetSlot D_00215CF0[];
extern unsigned int D_00215C98[];
extern unsigned int D_00215CA8[];
extern int D_00215CB0[];
extern int D_00215D70[];
extern float D_00215D60[];
extern float D_00215D68[];
extern const char D_0022BAE8[];

extern float *func_0BA558(int);
extern void func_0AE0D0(int, float *);
extern int func_0B3958(int, void *, float);
extern int func_0AD890(void *);
extern int func_0AD8C0(char *);
extern int func_0AD8F0(int *);
extern void func_0AE378(unsigned short *);
extern void func_0B4650(int, int, int, int, float, float, float, unsigned int, float);
extern void func_0B1CB8(short, short, short, short, short, short,
                        float, float, int, int, int, int, float);
extern void func_0AE2F8(void);
extern int func_0B38A8(unsigned int, int);
extern void func_0B3CF8(int, unsigned int, float);
extern void func_0B2728(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_0ADEF0(int);
extern void func_0AEDA8(short, short, const char *, float, float);

static inline void DrawIcon(int id, int mode, int x, int y, unsigned int color, float scale)
{
    func_0B4650(id, mode, x, y, scale, scale, 0.0f, color, 0.0f);
}

void func_0BD390(int index)
{
    struct GadgetSlot *slot;
    struct Rect rect;
    char text[64];
    int count;

    func_0AE0D0(index, func_0BA558(0));
    slot = &D_00215CF0[index];
    switch (slot->kind) {
    case 2:
    case 3:
    case 5:
    case 8:
        break;
    default:
        return;
    }

    if (D_00215C98[index]) {
        if (D_00215D70[index]) {
            int center;
            int y;
            int width;
            int filled;

            func_0B3958(0x69, &rect, 0.0f);
            center = func_0AD890(&rect);
            y = func_0AD8C0((char *)&rect);
            width = func_0AD8F0(&rect.left);
            filled = (int)((float)func_0AD8F0(&rect.left) * D_00215D60[index]);
            rect.right = rect.left + filled;
            func_0AE378((unsigned short *)&rect);
            DrawIcon(0x49b, 1, center - width + filled, y, slot->color, 1.0f);

            func_0B3958(0x6a, &rect, 0.0f);
            func_0B1CB8((short)(rect.left - 1), (short)(rect.top - 1),
                        (short)(rect.right + 1), (short)(rect.bottom + 1), 0, -3,
                        1.0f, 1.0f, 0xa0202020, 0xa0202020, 0xa0202020, 0xa0202020, 0.0f);
            func_0B1CB8(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0.0f);
            if (D_00215D70[index] == 2) {
                func_0B1CB8(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0.0f);
            } else {
                width = func_0AD8F0(&rect.left);
                rect.right = rect.left + (int)((float)width * D_00215D68[index]);
                func_0B1CB8(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff09a5d0, 0xff1c35ff, 0xff09a5d0, 0xff1c35ff, 0.0f);
            }
            func_0AE2F8();
        }
        func_0B38A8(0x49b, 0);
        func_0B3CF8(0x11, slot->color, 0.0f);
        func_0B38A8(0x49b, 1);
        func_0B2728(D_00215C98[index], 22, 18, 22, 22, slot->color);
        count = D_00215CB0[index];
        if (count > 0) {
            sprintf(text, D_0022BAE8, D_00215CA8[index], count);
            func_0ADEF0(slot->color);
            func_0AEDA8(52, 16, text, 0.75f, 0.75f);
        }
    }
    func_0AE2F8();
}
