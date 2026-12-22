/* RAC5 role
 * Symbol: func_0B7B88
 * Name: DrawGadgetSlotPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: medium
 * Behavior: Draws the gadget slot panel of one player. For slot kinds 2, 3,
 *   5 and 8 with an icon set in D_001FC7D8, it draws a clipped fill sprite and
 *   a framed bar scaled by the two ratios D_001FC8A0 and D_001FC8A8 when
 *   D_001FC8B0 is set, then the icon, and a count text when D_001FC7F0 is
 *   above zero.
 * Evidence: All state is read from arrays indexed by the argument, the
 *   extents come from func_0A8680, func_0A86B0 and func_0A86E0, and the text
 *   is formatted with sprintf from D_001FC7E8 and D_001FC7F0. The exact
 *   meaning of the slot kinds and of the bar state 2 is unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0B7B88; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0B7B88 */
struct Rect {
    int left, top, right, bottom;
};

struct GadgetSlot {
    unsigned int kind;
    char pad_04[0x14];
    unsigned int color;
    char pad_1c[0x1c];
};

extern struct GadgetSlot D_001FC830[];
extern unsigned int D_001FC7D8[];
extern unsigned int D_001FC7E8[];
extern int D_001FC7F0[];
extern int D_001FC8B0[];
extern float D_001FC8A0[];
extern float D_001FC8A8[];
extern const char D_00212168[];

extern float *func_0B4E68(int);
extern void func_0A8E80(int, float *);
extern int func_0AE708(int, void *, float);
extern int func_0A8680(void *);
extern int func_0A86B0(char *);
extern int func_0A86E0(int *);
extern void func_0A9128(unsigned short *);
extern void func_0AF400(int, int, int, int, float, float, float, unsigned int, float);
extern void func_0ACA68(short, short, short, short, short, short,
                        float, float, int, int, int, int, float);
extern void func_0A90A8(void);
extern int func_0AE658(unsigned int, int);
extern void func_0AEAA8(int, unsigned int, float);
extern void func_0AD4D8(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_0A8CA0(int);
extern void func_0A9B58(short, short, const char *, float, float);

static inline void DrawIcon(int id, int mode, int x, int y, unsigned int color, float scale)
{
    func_0AF400(id, mode, x, y, scale, scale, 0.0f, color, 0.0f);
}

void func_0B7B88(int index)
{
    struct GadgetSlot *slot;
    struct Rect rect;
    char text[64];
    int count;

    func_0A8E80(index, func_0B4E68(0));
    slot = &D_001FC830[index];
    switch (slot->kind) {
    case 2:
    case 3:
    case 5:
    case 8:
        break;
    default:
        return;
    }

    if (D_001FC7D8[index]) {
        if (D_001FC8B0[index]) {
            int center;
            int y;
            int width;
            int filled;

            func_0AE708(0x69, &rect, 0.0f);
            center = func_0A8680(&rect);
            y = func_0A86B0((char *)&rect);
            width = func_0A86E0(&rect.left);
            filled = (int)((float)func_0A86E0(&rect.left) * D_001FC8A0[index]);
            rect.right = rect.left + filled;
            func_0A9128((unsigned short *)&rect);
            DrawIcon(0x49b, 1, center - width + filled, y, slot->color, 1.0f);

            func_0AE708(0x6a, &rect, 0.0f);
            func_0ACA68((short)(rect.left - 1), (short)(rect.top - 1),
                        (short)(rect.right + 1), (short)(rect.bottom + 1), 0, -3,
                        1.0f, 1.0f, 0xa0202020, 0xa0202020, 0xa0202020, 0xa0202020, 0.0f);
            func_0ACA68(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0.0f);
            if (D_001FC8B0[index] == 2) {
                func_0ACA68(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0.0f);
            } else {
                width = func_0A86E0(&rect.left);
                rect.right = rect.left + (int)((float)width * D_001FC8A8[index]);
                func_0ACA68(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff09a5d0, 0xff1c35ff, 0xff09a5d0, 0xff1c35ff, 0.0f);
            }
            func_0A90A8();
        }
        func_0AE658(0x49b, 0);
        func_0AEAA8(0x11, slot->color, 0.0f);
        func_0AE658(0x49b, 1);
        func_0AD4D8(D_001FC7D8[index], 22, 18, 22, 22, slot->color);
        count = D_001FC7F0[index];
        if (count > 0) {
            sprintf(text, D_00212168, D_001FC7E8[index], count);
            func_0A8CA0(slot->color);
            func_0A9B58(52, 16, text, 0.75f, 0.75f);
        }
    }
    func_0A90A8();
}
