/* RAC5 role
 * Symbol: func_098228
 * Name: DrawGadgetSlotPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: medium
 * Behavior: Draws the gadget slot panel of one player. For slot kinds 2, 3,
 *   5 and 8 with an icon set in D_00151458, it draws a clipped fill sprite and
 *   a framed bar scaled by the two ratios D_00151520 and D_00151528 when
 *   D_00151530 is set, then the icon, and a count text when D_00151470 is
 *   above zero.
 * Evidence: All state is read from arrays indexed by the argument, the
 *   extents come from func_088F48, func_088F78 and func_088FA8, and the text
 *   is formatted with sprintf from D_00151468 and D_00151470. The exact
 *   meaning of the slot kinds and of the bar state 2 is unknown.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x098228; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x098228 */
struct Rect {
    int left, top, right, bottom;
};

struct GadgetSlot {
    unsigned int kind;
    char pad_04[0x14];
    unsigned int color;
    char pad_1c[0x1c];
};

extern struct GadgetSlot D_001514B0[];
extern unsigned int D_00151458[];
extern unsigned int D_00151468[];
extern int D_00151470[];
extern int D_00151530[];
extern float D_00151520[];
extern float D_00151528[];
extern const char D_001668E8[];

extern float *func_095420(int);
extern void func_089748(int, float *);
extern int func_08EFD0(int, void *, float);
extern int func_088F48(void *);
extern int func_088F78(char *);
extern int func_088FA8(int *);
extern void func_0899F0(unsigned short *);
extern void func_08FCC8(int, int, int, int, float, float, float, unsigned int, float);
extern void func_08D330(short, short, short, short, short, short,
                        float, float, int, int, int, int, float);
extern void func_089970(void);
extern int func_08EF20(unsigned int, int);
extern void func_08F370(int, unsigned int, float);
extern void func_08DDA0(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_089568(int);
extern void func_08A420(short, short, const char *, float, float);

static inline void DrawIcon(int id, int mode, int x, int y, unsigned int color, float scale)
{
    func_08FCC8(id, mode, x, y, scale, scale, 0.0f, color, 0.0f);
}

void func_098228(int index)
{
    struct GadgetSlot *slot;
    struct Rect rect;
    char text[64];
    int count;

    func_089748(index, func_095420(0));
    slot = &D_001514B0[index];
    switch (slot->kind) {
    case 2:
    case 3:
    case 5:
    case 8:
        break;
    default:
        return;
    }

    if (D_00151458[index]) {
        if (D_00151530[index]) {
            int center;
            int y;
            int width;
            int filled;

            func_08EFD0(0x69, &rect, 0.0f);
            center = func_088F48(&rect);
            y = func_088F78((char *)&rect);
            width = func_088FA8(&rect.left);
            filled = (int)((float)func_088FA8(&rect.left) * D_00151520[index]);
            rect.right = rect.left + filled;
            func_0899F0((unsigned short *)&rect);
            DrawIcon(0x49b, 1, center - width + filled, y, slot->color, 1.0f);

            func_08EFD0(0x6a, &rect, 0.0f);
            func_08D330((short)(rect.left - 1), (short)(rect.top - 1),
                        (short)(rect.right + 1), (short)(rect.bottom + 1), 0, -3,
                        1.0f, 1.0f, 0xa0202020, 0xa0202020, 0xa0202020, 0xa0202020, 0.0f);
            func_08D330(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0.0f);
            if (D_00151530[index] == 2) {
                func_08D330(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0.0f);
            } else {
                width = func_088FA8(&rect.left);
                rect.right = rect.left + (int)((float)width * D_00151528[index]);
                func_08D330(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff09a5d0, 0xff1c35ff, 0xff09a5d0, 0xff1c35ff, 0.0f);
            }
            func_089970();
        }
        func_08EF20(0x49b, 0);
        func_08F370(0x11, slot->color, 0.0f);
        func_08EF20(0x49b, 1);
        func_08DDA0(D_00151458[index], 22, 18, 22, 22, slot->color);
        count = D_00151470[index];
        if (count > 0) {
            sprintf(text, D_001668E8, D_00151468[index], count);
            func_089568(slot->color);
            func_08A420(52, 16, text, 0.75f, 0.75f);
        }
    }
    func_089970();
}
