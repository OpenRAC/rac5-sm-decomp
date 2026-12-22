/* RAC5 role
 * Symbol: func_0B1418
 * Name: DrawGadgetSlotPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: medium
 * Behavior: Draws the gadget slot panel of one player. For slot kinds 2, 3,
 *   5 and 8 with an icon set in D_001CD458, it draws a clipped fill sprite and
 *   a framed bar scaled by the two ratios D_001CD520 and D_001CD528 when
 *   D_001CD530 is set, then the icon, and a count text when D_001CD470 is
 *   above zero.
 * Evidence: All state is read from arrays indexed by the argument, the
 *   extents come from func_0A1EF8, func_0A1F28 and func_0A1F58, and the text
 *   is formatted with sprintf from D_001CD468 and D_001CD470. The exact
 *   meaning of the slot kinds and of the bar state 2 is unknown.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0B1418; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0B1418 */
struct Rect {
    int left, top, right, bottom;
};

struct GadgetSlot {
    unsigned int kind;
    char pad_04[0x14];
    unsigned int color;
    char pad_1c[0x1c];
};

extern struct GadgetSlot D_001CD4B0[];
extern unsigned int D_001CD458[];
extern unsigned int D_001CD468[];
extern int D_001CD470[];
extern int D_001CD530[];
extern float D_001CD520[];
extern float D_001CD528[];
extern const char D_001E2EE8[];

extern float *func_0AE6E0(int);
extern void func_0A26F8(int, float *);
extern int func_0A7F80(int, void *, float);
extern int func_0A1EF8(void *);
extern int func_0A1F28(char *);
extern int func_0A1F58(int *);
extern void func_0A29A0(unsigned short *);
extern void func_0A8C78(int, int, int, int, float, float, float, unsigned int, float);
extern void func_0A62E0(short, short, short, short, short, short,
                        float, float, int, int, int, int, float);
extern void func_0A2920(void);
extern int func_0A7ED0(unsigned int, int);
extern void func_0A8320(int, unsigned int, float);
extern void func_0A6D50(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_0A2518(int);
extern void func_0A33D0(short, short, const char *, float, float);

static inline void DrawIcon(int id, int mode, int x, int y, unsigned int color, float scale)
{
    func_0A8C78(id, mode, x, y, scale, scale, 0.0f, color, 0.0f);
}

void func_0B1418(int index)
{
    struct GadgetSlot *slot;
    struct Rect rect;
    char text[64];
    int count;

    func_0A26F8(index, func_0AE6E0(0));
    slot = &D_001CD4B0[index];
    switch (slot->kind) {
    case 2:
    case 3:
    case 5:
    case 8:
        break;
    default:
        return;
    }

    if (D_001CD458[index]) {
        if (D_001CD530[index]) {
            int center;
            int y;
            int width;
            int filled;

            func_0A7F80(0x69, &rect, 0.0f);
            center = func_0A1EF8(&rect);
            y = func_0A1F28((char *)&rect);
            width = func_0A1F58(&rect.left);
            filled = (int)((float)func_0A1F58(&rect.left) * D_001CD520[index]);
            rect.right = rect.left + filled;
            func_0A29A0((unsigned short *)&rect);
            DrawIcon(0x49b, 1, center - width + filled, y, slot->color, 1.0f);

            func_0A7F80(0x6a, &rect, 0.0f);
            func_0A62E0((short)(rect.left - 1), (short)(rect.top - 1),
                        (short)(rect.right + 1), (short)(rect.bottom + 1), 0, -3,
                        1.0f, 1.0f, 0xa0202020, 0xa0202020, 0xa0202020, 0xa0202020, 0.0f);
            func_0A62E0(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0.0f);
            if (D_001CD530[index] == 2) {
                func_0A62E0(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0.0f);
            } else {
                width = func_0A1F58(&rect.left);
                rect.right = rect.left + (int)((float)width * D_001CD528[index]);
                func_0A62E0(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff09a5d0, 0xff1c35ff, 0xff09a5d0, 0xff1c35ff, 0.0f);
            }
            func_0A2920();
        }
        func_0A7ED0(0x49b, 0);
        func_0A8320(0x11, slot->color, 0.0f);
        func_0A7ED0(0x49b, 1);
        func_0A6D50(D_001CD458[index], 22, 18, 22, 22, slot->color);
        count = D_001CD470[index];
        if (count > 0) {
            sprintf(text, D_001E2EE8, D_001CD468[index], count);
            func_0A2518(slot->color);
            func_0A33D0(52, 16, text, 0.75f, 0.75f);
        }
    }
    func_0A2920();
}
