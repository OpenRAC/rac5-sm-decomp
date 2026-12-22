/* RAC5 role
 * Symbol: func_0B0E78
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
 *   the numbers from D_001CD460 and func_025DD8, and func_0A7F80 with
 *   GetCenterX gives the centre of the rectangle. The meaning of the slot
 *   kinds is not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0B0E78; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0B0E78 */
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

extern struct StatusSlot D_001CD538[];
extern struct ScreenConfig *D_001C4C2C;
extern float D_001CD618[];
extern int D_001CD460[];
extern const char D_001E2ED0[];
extern const char D_001E2ED8[];
extern const char D_001E2EE0[];

extern int func_0AE6E0(int index);
extern void func_0A26F8(int, float *);
extern void func_0A8320(int, unsigned int, float);
extern void func_0A6D50(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_0A2518(int);
extern void func_0A4970(short, short, const char *, float, float);
extern int func_025AC8(void);
extern int func_025DD8(void);
extern int func_0A7F80(unsigned int id, int *out, float v);
extern unsigned int func_1BBF50(float input);
extern int func_0A1EF8(int *value);
extern void func_0A42C0(short, short, const char *, float, float);
extern void func_0A2920(void);

void func_0B0E78(int index)
{
    struct StatusSlot *slot;
    char text[256];
    struct Rect label;
    float scale;
    short x;
    int resource;
    int count;
    int y;

    func_0A26F8(index, (float *)func_0AE6E0(1));
    slot = &D_001CD538[index];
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
    func_0A8320(7, slot->color, 0.0f);
    scale = D_001CD618[index] * 0.8f + 1.0f;
    func_0A6D50(7, 458, 18, (unsigned short)(int)(scale * 28.0f),
                (unsigned short)(int)(scale * 22.0f), slot->color);
    if (D_001CD460[index] > 9999999) {
        sprintf(text, D_001E2ED0, 9999999);
        x = 437;
    } else {
        sprintf(text, D_001E2ED8, D_001CD460[index]);
    }
    func_0A2518(slot->color);
    func_0A4970(x, 16, text, 0.75f, 0.75f);

    if (func_025AC8()) {
        resource = D_001C4C2C->resource;
        switch (resource) {
        case 15:
        case 21:
        case 22:
        case 23:
            break;
        default:
            count = func_025DD8();
            sprintf(text, D_001E2EE0, count);
            func_0A7F80(0x30, &label.left, 0.0f);
            func_0A2518(slot->color);
            y = func_1BBF50((float)(label.bottom - label.top) * 0.5f);
            y += label.top;
            func_0A42C0(func_0A1EF8(&label.left), y, text, 1.25f, 1.25f);
            break;
        }
    }
    func_0A2920();
}
