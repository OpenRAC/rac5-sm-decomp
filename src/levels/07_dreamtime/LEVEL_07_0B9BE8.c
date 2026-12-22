/* RAC5 role
 * Symbol: func_0B9BE8
 * Name: DrawGadgetSlotPanel
 * Kind: descriptive
 * Subsystem: HUD / Gadget slot
 * Confidence: medium
 * Behavior: Draws the gadget slot panel of one player. For slot kinds 2, 3,
 *   5 and 8 with an icon set in D_00210AD8, it draws a clipped fill sprite and
 *   a framed bar scaled by the two ratios D_00210BA0 and D_00210BA8 when
 *   D_00210BB0 is set, then the icon, and a count text when D_00210AF0 is
 *   above zero.
 * Evidence: All state is read from arrays indexed by the argument, the
 *   extents come from func_0AA680, func_0AA6B0 and func_0AA6E0, and the text
 *   is formatted with sprintf from D_00210AE8 and D_00210AF0. The exact
 *   meaning of the slot kinds and of the bar state 2 is unknown.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0B9BE8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0B9BE8 */
struct Rect {
    int left, top, right, bottom;
};

struct GadgetSlot {
    unsigned int kind;
    char pad_04[0x14];
    unsigned int color;
    char pad_1c[0x1c];
};

extern struct GadgetSlot D_00210B30[];
extern unsigned int D_00210AD8[];
extern unsigned int D_00210AE8[];
extern int D_00210AF0[];
extern int D_00210BB0[];
extern float D_00210BA0[];
extern float D_00210BA8[];
extern const char D_00226E68[];

extern float *func_0B6EC8(int);
extern void func_0AAE80(int, float *);
extern int func_0B0708(int, void *, float);
extern int func_0AA680(void *);
extern int func_0AA6B0(char *);
extern int func_0AA6E0(int *);
extern void func_0AB128(unsigned short *);
extern void func_0B1400(int, int, int, int, float, float, float, unsigned int, float);
extern void func_0AEA68(short, short, short, short, short, short,
                        float, float, int, int, int, int, float);
extern void func_0AB0A8(void);
extern int func_0B0658(unsigned int, int);
extern void func_0B0AA8(int, unsigned int, float);
extern void func_0AF4D8(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_0AACA0(int);
extern void func_0ABB58(short, short, const char *, float, float);

static inline void DrawIcon(int id, int mode, int x, int y, unsigned int color, float scale)
{
    func_0B1400(id, mode, x, y, scale, scale, 0.0f, color, 0.0f);
}

void func_0B9BE8(int index)
{
    struct GadgetSlot *slot;
    struct Rect rect;
    char text[64];
    int count;

    func_0AAE80(index, func_0B6EC8(0));
    slot = &D_00210B30[index];
    switch (slot->kind) {
    case 2:
    case 3:
    case 5:
    case 8:
        break;
    default:
        return;
    }

    if (D_00210AD8[index]) {
        if (D_00210BB0[index]) {
            int center;
            int y;
            int width;
            int filled;

            func_0B0708(0x69, &rect, 0.0f);
            center = func_0AA680(&rect);
            y = func_0AA6B0((char *)&rect);
            width = func_0AA6E0(&rect.left);
            filled = (int)((float)func_0AA6E0(&rect.left) * D_00210BA0[index]);
            rect.right = rect.left + filled;
            func_0AB128((unsigned short *)&rect);
            DrawIcon(0x49b, 1, center - width + filled, y, slot->color, 1.0f);

            func_0B0708(0x6a, &rect, 0.0f);
            func_0AEA68((short)(rect.left - 1), (short)(rect.top - 1),
                        (short)(rect.right + 1), (short)(rect.bottom + 1), 0, -3,
                        1.0f, 1.0f, 0xa0202020, 0xa0202020, 0xa0202020, 0xa0202020, 0.0f);
            func_0AEA68(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0.0f);
            if (D_00210BB0[index] == 2) {
                func_0AEA68(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0xff60ffff, 0.0f);
            } else {
                width = func_0AA6E0(&rect.left);
                rect.right = rect.left + (int)((float)width * D_00210BA8[index]);
                func_0AEA68(rect.left, rect.top, rect.right, rect.bottom, 0, -3,
                        1.0f, 1.0f, 0xff09a5d0, 0xff1c35ff, 0xff09a5d0, 0xff1c35ff, 0.0f);
            }
            func_0AB0A8();
        }
        func_0B0658(0x49b, 0);
        func_0B0AA8(0x11, slot->color, 0.0f);
        func_0B0658(0x49b, 1);
        func_0AF4D8(D_00210AD8[index], 22, 18, 22, 22, slot->color);
        count = D_00210AF0[index];
        if (count > 0) {
            sprintf(text, D_00226E68, D_00210AE8[index], count);
            func_0AACA0(slot->color);
            func_0ABB58(52, 16, text, 0.75f, 0.75f);
        }
    }
    func_0AB0A8();
}
