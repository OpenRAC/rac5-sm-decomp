/* RAC5 role
 * Symbol: func_090BA8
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
 *   the numbers from D_0010CF40 and func_022BE8, and func_0874F0 with
 *   GetCenterX gives the centre of the rectangle. The meaning of the slot
 *   kinds is not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x090BA8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x090BA8 */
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

extern struct StatusSlot D_0010D018[];
extern struct ScreenConfig *D_00104194;
extern float D_0010D0F8[];
extern int D_0010CF40[];
extern const char D_00127F00[];
extern const char D_00127F08[];
extern const char D_00127F10[];

extern int func_08E3C0(int index);
extern void func_081C38(int, float *);
extern void func_087890(int, unsigned int, float);
extern void func_0862C0(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_081A58(int);
extern void func_083EE0(short, short, const char *, float, float);
extern int func_022980(void);
extern int func_022BE8(void);
extern int func_0874F0(unsigned int id, int *out, float v);
extern unsigned int func_0F9448(float input);
extern int func_081408(int *value);
extern void func_083830(short, short, const char *, float, float);
extern void func_081E90(void);

void func_090BA8(int index)
{
    struct StatusSlot *slot;
    char text[256];
    struct Rect label;
    float scale;
    short x;
    int resource;
    int count;
    int y;

    func_081C38(index, (float *)func_08E3C0(1));
    slot = &D_0010D018[index];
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
    func_087890(7, slot->color, 0.0f);
    scale = D_0010D0F8[index] * 0.8f + 1.0f;
    func_0862C0(7, 458, 18, (unsigned short)(int)(scale * 28.0f),
                (unsigned short)(int)(scale * 22.0f), slot->color);
    if (D_0010CF40[index] > 9999999) {
        sprintf(text, D_00127F00, 9999999);
        x = 437;
    } else {
        sprintf(text, D_00127F08, D_0010CF40[index]);
    }
    func_081A58(slot->color);
    func_083EE0(x, 16, text, 0.75f, 0.75f);

    if (func_022980()) {
        resource = D_00104194->resource;
        switch (resource) {
        case 15:
        case 21:
        case 22:
        case 23:
            break;
        default:
            count = func_022BE8();
            sprintf(text, D_00127F10, count);
            func_0874F0(0x30, &label.left, 0.0f);
            func_081A58(slot->color);
            y = func_0F9448((float)(label.bottom - label.top) * 0.5f);
            y += label.top;
            func_083830(func_081408(&label.left), y, text, 1.25f, 1.25f);
            break;
        }
    }
    func_081E90();
}
