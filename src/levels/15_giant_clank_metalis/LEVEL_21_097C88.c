/* RAC5 role
 * Symbol: func_097C88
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
 *   the numbers from D_00151460 and func_022458, and func_08EFD0 with
 *   GetCenterX gives the centre of the rectangle. The meaning of the slot
 *   kinds is not known.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x097C88; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x097C88 */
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

extern struct StatusSlot D_00151538[];
extern struct ScreenConfig *D_00148C2C;
extern float D_00151618[];
extern int D_00151460[];
extern const char D_001668D0[];
extern const char D_001668D8[];
extern const char D_001668E0[];

extern int func_095420(int index);
extern void func_089748(int, float *);
extern void func_08F370(int, unsigned int, float);
extern void func_08DDA0(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_089568(int);
extern void func_08B9C0(short, short, const char *, float, float);
extern int func_022148(void);
extern int func_022458(void);
extern int func_08EFD0(unsigned int id, int *out, float v);
extern unsigned int func_13FF70(float input);
extern int func_088F48(int *value);
extern void func_08B310(short, short, const char *, float, float);
extern void func_089970(void);

void func_097C88(int index)
{
    struct StatusSlot *slot;
    char text[256];
    struct Rect label;
    float scale;
    short x;
    int resource;
    int count;
    int y;

    func_089748(index, (float *)func_095420(1));
    slot = &D_00151538[index];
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
    func_08F370(7, slot->color, 0.0f);
    scale = D_00151618[index] * 0.8f + 1.0f;
    func_08DDA0(7, 458, 18, (unsigned short)(int)(scale * 28.0f),
                (unsigned short)(int)(scale * 22.0f), slot->color);
    if (D_00151460[index] > 9999999) {
        sprintf(text, D_001668D0, 9999999);
        x = 437;
    } else {
        sprintf(text, D_001668D8, D_00151460[index]);
    }
    func_089568(slot->color);
    func_08B9C0(x, 16, text, 0.75f, 0.75f);

    if (func_022148()) {
        resource = D_00148C2C->resource;
        switch (resource) {
        case 15:
        case 21:
        case 22:
        case 23:
            break;
        default:
            count = func_022458();
            sprintf(text, D_001668E0, count);
            func_08EFD0(0x30, &label.left, 0.0f);
            func_089568(slot->color);
            y = func_13FF70((float)(label.bottom - label.top) * 0.5f);
            y += label.top;
            func_08B310(func_088F48(&label.left), y, text, 1.25f, 1.25f);
            break;
        }
    }
    func_089970();
}
