/* RAC5 role
 * Symbol: func_0A6108
 * Name: DrawGadgetSlotPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: medium
 * Behavior: Draws the gadget slot panel of one player. For slot kinds 2, 3,
 *   5 and 8 with an icon set in D_0019DE58, it draws a clipped fill sprite and
 *   a framed bar scaled by the two ratios D_0019DF20 and D_0019DF28 when
 *   D_0019DF30 is set, then the icon, and a count text when D_0019DE70 is
 *   above zero.
 * Evidence: All state is read from arrays indexed by the argument, the
 *   extents come from func_096208, func_096238 and func_096268, and the text
 *   is formatted with sprintf from D_0019DE68 and D_0019DE70. The exact
 *   meaning of the slot kinds and of the bar state 2 is unknown.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0A6108; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0A6108 */
struct Rect {
    int left, top, right, bottom;
};

struct GadgetSlot {
    unsigned int kind;
    char pad_04[0x14];
    unsigned int color;
    char pad_1c[0x1c];
};

extern struct GadgetSlot D_0019DEB0[];
extern unsigned int D_0019DE58[];
extern unsigned int D_0019DE68[];
extern int D_0019DE70[];
extern int D_0019DF30[];
extern float D_0019DF20[];
extern float D_0019DF28[];
extern const char D_001BA318[];

extern float *func_0A3228(int);
extern void func_096A38(int, float *);
extern int func_09C2F0(int, void *, float);
extern int func_096208(void *);
extern int func_096238(char *);
extern int func_096268(int *);
extern void func_096D10(unsigned short *);
extern void func_09CFE8(int, int, int, int, float, float, float, unsigned int, float);
extern void func_09A650(short, short, short, short, short, short,
                        float, float, int, int, int, int, float);
extern void func_096C90(void);
extern int func_09C240(unsigned int, int);
extern void func_09C690(int, unsigned int, float);
extern void func_09B0C0(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_096858(int);
extern void func_097740(short, short, const char *, float, float);

static inline void DrawIcon(int id, int mode, int x, int y, unsigned int color, float scale)
{
    func_09CFE8(id, mode, x, y, scale, scale, 0.0f, color, 0.0f);
}

void func_0A6108(int index)
{
    struct GadgetSlot *slot;
    struct Rect rect;
    char text[64];
    int count;

    func_096A38(index, func_0A3228(0));
    slot = &D_0019DEB0[index];
    switch (slot->kind) {
    case 2:
    case 3:
    case 5:
    case 8:
        break;
    default:
        return;
    }

    if (D_0019DE58[index]) {
        if (D_0019DF30[index]) {
            int center;
            int y;
            int width;
            int filled;

            func_09C2F0(0x69, &rect, 0.0f);
            center = func_096208(&rect);
            y = func_096238((char *)&rect);
            width = func_096268(&rect.left);
            filled = (int)((float)func_096268(&rect.left) * D_0019DF20[index]);
            rect.right = rect.left + filled;
            func_096D10((unsigned short *)&rect);
            DrawIcon(0x49b, 1, center - width + filled, y, slot->color, 1.0f);

            func_09C2F0(0x6a, &rect, 0.0f);
            func_09A650((short)(rect.left - 1), (short)(rect.top - 1),
                        (short)(rect.right + 1), (short)(rect.bottom + 1), 0, -3,
                        1.0f, 1.0f, 0xa0202020, 0xa0202020, 0xa0202020, 0xa0202020, 0.0f);
            func_09A650(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0.0f);
            if (D_0019DF30[index] == 2) {
                func_09A650(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0.0f);
            } else {
                width = func_096268(&rect.left);
                rect.right = rect.left + (int)((float)width * D_0019DF28[index]);
                func_09A650(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff09a5d0, 0xff1c35ff, 0xff09a5d0, 0xff1c35ff, 0.0f);
            }
            func_096C90();
        }
        func_09C240(0x49b, 0);
        func_09C690(0x11, slot->color, 0.0f);
        func_09C240(0x49b, 1);
        func_09B0C0(D_0019DE58[index], 22, 18, 22, 22, slot->color);
        count = D_0019DE70[index];
        if (count > 0) {
            sprintf(text, D_001BA318, D_0019DE68[index], count);
            func_096858(slot->color);
            func_097740(52, 16, text, 0.75f, 0.75f);
        }
    }
    func_096C90();
}
