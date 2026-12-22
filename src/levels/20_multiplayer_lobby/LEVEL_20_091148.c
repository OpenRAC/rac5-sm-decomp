/* RAC5 role
 * Symbol: func_091148
 * Name: DrawGadgetSlotPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: medium
 * Behavior: Draws the gadget slot panel of one player. For slot kinds 2, 3,
 *   5 and 8 with an icon set in D_0010CF38, it draws a clipped fill sprite and
 *   a framed bar scaled by the two ratios D_0010D000 and D_0010D008 when
 *   D_0010D010 is set, then the icon, and a count text when D_0010CF50 is
 *   above zero.
 * Evidence: All state is read from arrays indexed by the argument, the
 *   extents come from func_081408, func_081438 and func_081468, and the text
 *   is formatted with sprintf from D_0010CF48 and D_0010CF50. The exact
 *   meaning of the slot kinds and of the bar state 2 is unknown.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x091148; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x091148 */
struct Rect {
    int left, top, right, bottom;
};

struct GadgetSlot {
    unsigned int kind;
    char pad_04[0x14];
    unsigned int color;
    char pad_1c[0x1c];
};

extern struct GadgetSlot D_0010CF90[];
extern unsigned int D_0010CF38[];
extern unsigned int D_0010CF48[];
extern int D_0010CF50[];
extern int D_0010D010[];
extern float D_0010D000[];
extern float D_0010D008[];
extern const char D_00127F18[];

extern float *func_08E3C0(int);
extern void func_081C38(int, float *);
extern int func_0874F0(int, void *, float);
extern int func_081408(void *);
extern int func_081438(char *);
extern int func_081468(int *);
extern void func_081F10(unsigned short *);
extern void func_0881E8(int, int, int, int, float, float, float, unsigned int, float);
extern void func_085850(short, short, short, short, short, short,
                        float, float, int, int, int, int, float);
extern void func_081E90(void);
extern int func_087440(unsigned int, int);
extern void func_087890(int, unsigned int, float);
extern void func_0862C0(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_081A58(int);
extern void func_082940(short, short, const char *, float, float);

static inline void DrawIcon(int id, int mode, int x, int y, unsigned int color, float scale)
{
    func_0881E8(id, mode, x, y, scale, scale, 0.0f, color, 0.0f);
}

void func_091148(int index)
{
    struct GadgetSlot *slot;
    struct Rect rect;
    char text[64];
    int count;

    func_081C38(index, func_08E3C0(0));
    slot = &D_0010CF90[index];
    switch (slot->kind) {
    case 2:
    case 3:
    case 5:
    case 8:
        break;
    default:
        return;
    }

    if (D_0010CF38[index]) {
        if (D_0010D010[index]) {
            int center;
            int y;
            int width;
            int filled;

            func_0874F0(0x69, &rect, 0.0f);
            center = func_081408(&rect);
            y = func_081438((char *)&rect);
            width = func_081468(&rect.left);
            filled = (int)((float)func_081468(&rect.left) * D_0010D000[index]);
            rect.right = rect.left + filled;
            func_081F10((unsigned short *)&rect);
            DrawIcon(0x49b, 1, center - width + filled, y, slot->color, 1.0f);

            func_0874F0(0x6a, &rect, 0.0f);
            func_085850((short)(rect.left - 1), (short)(rect.top - 1),
                        (short)(rect.right + 1), (short)(rect.bottom + 1), 0, -3,
                        1.0f, 1.0f, 0xa0202020, 0xa0202020, 0xa0202020, 0xa0202020, 0.0f);
            func_085850(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0.0f);
            if (D_0010D010[index] == 2) {
                func_085850(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0.0f);
            } else {
                width = func_081468(&rect.left);
                rect.right = rect.left + (int)((float)width * D_0010D008[index]);
                func_085850(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff09a5d0, 0xff1c35ff, 0xff09a5d0, 0xff1c35ff, 0.0f);
            }
            func_081E90();
        }
        func_087440(0x49b, 0);
        func_087890(0x11, slot->color, 0.0f);
        func_087440(0x49b, 1);
        func_0862C0(D_0010CF38[index], 22, 18, 22, 22, slot->color);
        count = D_0010CF50[index];
        if (count > 0) {
            sprintf(text, D_00127F18, D_0010CF48[index], count);
            func_081A58(slot->color);
            func_082940(52, 16, text, 0.75f, 0.75f);
        }
    }
    func_081E90();
}
