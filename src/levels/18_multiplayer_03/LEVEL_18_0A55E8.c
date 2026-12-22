/* RAC5 role
 * Symbol: func_0A55E8
 * Name: DrawCounterPanel
 * Kind: descriptive
 * Subsystem: HUD / Counter
 * Confidence: medium
 * Behavior: Draws the counter panel of a status slot when its kind is 2, 3,
 *   5 or 8. It draws an icon whose size follows the slot pulse value, then the
 *   slot number limited to 9999999. When the level test succeeds and the level
 *   resource is not 15, 21, 22 or 23, it also draws a second number centred in
 *   a layout rectangle. It returns nothing.
 * Evidence: HUDOFFSET_GetOffset supplies the panel offset, sprintf formats
 *   the numbers from D_001ABCE0 and func_025678, and func_09BE08 with
 *   GetCenterX gives the centre of the rectangle. The meaning of the slot
 *   kinds is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0A55E8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0A55E8 */
struct Rect {
    int left, top, right, bottom;
};

struct StatusSlot {
    unsigned int kind;
    char pad_04[0x14];
    unsigned int color;
    char pad_1c[0x1c];
};

struct ScreenConfig {
    char pad_00[0x1c6c];
    int resource;
    int count;
};

extern struct StatusSlot D_001ABDB8[];
extern struct ScreenConfig *D_001A2F34;
extern float D_001ABE98[];
extern int D_001ABCE0[];
extern const char D_001C8400[];
extern const char D_001C8408[];
extern const char D_001C8410[];

extern int func_0A2D40(int index);
extern void func_096550(int, float *);
extern void func_09C1A8(int, unsigned int, float);
extern void func_09ABD8(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_096370(int);
extern void func_0987F8(short, short, const char *, float, float);
extern int func_025410(void);
extern int func_025678(void);
extern int func_09BE08(unsigned int id, int *out, float v);
extern unsigned int func_1981B8(float input);
extern int func_095D20(int *value);
extern void func_098148(short, short, const char *, float, float);
extern void func_0967A8(void);

void func_0A55E8(int index)
{
    struct StatusSlot *slot;
    char text[256];
    struct Rect label;
    float scale;
    short x;
    int resource;
    int count;
    int y;

    func_096550(index, (float *)func_0A2D40(1));
    slot = &D_001ABDB8[index];
    switch (slot->kind) {
    case 2:
    case 3:
    case 5:
    case 8:
        break;
    default:
        return;
    }

    x = 432;
    func_09C1A8(7, slot->color, 0.0f);
    scale = D_001ABE98[index] * 0.8f + 1.0f;
    func_09ABD8(7, 458, 18, (unsigned short)(int)(scale * 28.0f),
                (unsigned short)(int)(scale * 22.0f), slot->color);
    if (D_001ABCE0[index] > 9999999) {
        sprintf(text, D_001C8400, 9999999);
        x = 437;
    } else {
        sprintf(text, D_001C8408, D_001ABCE0[index]);
    }
    func_096370(slot->color);
    func_0987F8(x, 16, text, 0.75f, 0.75f);

    if (func_025410()) {
        resource = D_001A2F34->resource;
        switch (resource) {
        case 15:
        case 21:
        case 22:
        case 23:
            break;
        default:
            count = func_025678();
            sprintf(text, D_001C8410, count);
            func_09BE08(0x30, &label.left, 0.0f);
            func_096370(slot->color);
            y = func_1981B8((float)(label.bottom - label.top) * 0.5f);
            y += label.top;
            func_098148(func_095D20(&label.left), y, text, 1.25f, 1.25f);
            break;
        }
    }
    func_0967A8();
}
