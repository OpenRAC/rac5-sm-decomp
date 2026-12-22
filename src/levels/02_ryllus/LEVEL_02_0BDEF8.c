/* RAC5 role
 * Symbol: func_0BDEF8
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
 *   the numbers from D_002117A0 and func_028E38, and func_0B5018 with
 *   GetCenterX gives the centre of the rectangle. The meaning of the slot
 *   kinds is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0BDEF8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0BDEF8 */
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

extern struct StatusSlot D_00211878[];
extern struct ScreenConfig *D_00208C2C;
extern float D_00211958[];
extern int D_002117A0[];
extern const char D_002270D0[];
extern const char D_002270D8[];
extern const char D_002270E0[];

extern int func_0BB778(int index);
extern void func_0AF790(int, float *);
extern void func_0B53B8(int, unsigned int, float);
extern void func_0B3DE8(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_0AF5B0(int);
extern void func_0B1A08(short, short, const char *, float, float);
extern int func_028A78(void);
extern int func_028E38(void);
extern int func_0B5018(unsigned int id, int *out, float v);
extern unsigned int func_1FFF10(float input);
extern int func_0AEF90(int *value);
extern void func_0B1358(short, short, const char *, float, float);
extern void func_0AF9B8(void);

void func_0BDEF8(int index)
{
    struct StatusSlot *slot;
    char text[256];
    struct Rect label;
    float scale;
    short x;
    int resource;
    int count;
    int y;

    func_0AF790(index, (float *)func_0BB778(1));
    slot = &D_00211878[index];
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
    func_0B53B8(7, slot->color, 0.0f);
    scale = D_00211958[index] * 0.8f + 1.0f;
    func_0B3DE8(7, 458, 18, (unsigned short)(int)(scale * 28.0f),
                (unsigned short)(int)(scale * 22.0f), slot->color);
    if (D_002117A0[index] > 9999999) {
        sprintf(text, D_002270D0, 9999999);
        x = 437;
    } else {
        sprintf(text, D_002270D8, D_002117A0[index]);
    }
    func_0AF5B0(slot->color);
    func_0B1A08(x, 16, text, 0.75f, 0.75f);

    if (func_028A78()) {
        resource = D_00208C2C->resource;
        switch (resource) {
        case 15:
        case 21:
        case 22:
        case 23:
            break;
        default:
            count = func_028E38();
            sprintf(text, D_002270E0, count);
            func_0B5018(0x30, &label.left, 0.0f);
            func_0AF5B0(slot->color);
            y = func_1FFF10((float)(label.bottom - label.top) * 0.5f);
            y += label.top;
            func_0B1358(func_0AEF90(&label.left), y, text, 1.25f, 1.25f);
            break;
        }
    }
    func_0AF9B8();
}
