/* RAC5 role
 * Symbol: func_0B8930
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
 *   the numbers from D_002057E0 and func_027F58, and func_0AF820 with
 *   GetCenterX gives the centre of the rectangle. The meaning of the slot
 *   kinds is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0B8930; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0B8930 */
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

extern struct StatusSlot D_002058B8[];
extern struct ScreenConfig *D_001FCFAC;
extern float D_00205998[];
extern int D_002057E0[];
extern const char D_0021B0D0[];
extern const char D_0021B0D8[];
extern const char D_0021B0E0[];

extern int func_0B6040(int index);
extern void func_0A9F98(int, float *);
extern void func_0AFBC0(int, unsigned int, float);
extern void func_0AE5F0(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_0A9DB8(int);
extern void func_0AC210(short, short, const char *, float, float);
extern int func_027B98(void);
extern int func_027F58(void);
extern int func_0AF820(unsigned int id, int *out, float v);
extern unsigned int func_1F42D0(float input);
extern int func_0A9798(int *value);
extern void func_0ABB60(short, short, const char *, float, float);
extern void func_0AA1C0(void);

void func_0B8930(int index)
{
    struct StatusSlot *slot;
    char text[256];
    struct Rect label;
    float scale;
    short x;
    int resource;
    int count;
    int y;

    func_0A9F98(index, (float *)func_0B6040(1));
    slot = &D_002058B8[index];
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
    func_0AFBC0(7, slot->color, 0.0f);
    scale = D_00205998[index] * 0.8f + 1.0f;
    func_0AE5F0(7, 458, 18, (unsigned short)(int)(scale * 28.0f),
                (unsigned short)(int)(scale * 22.0f), slot->color);
    if (D_002057E0[index] > 9999999) {
        sprintf(text, D_0021B0D0, 9999999);
        x = 437;
    } else {
        sprintf(text, D_0021B0D8, D_002057E0[index]);
    }
    func_0A9DB8(slot->color);
    func_0AC210(x, 16, text, 0.75f, 0.75f);

    if (func_027B98()) {
        resource = D_001FCFAC->resource;
        switch (resource) {
        case 15:
        case 21:
        case 22:
        case 23:
            break;
        default:
            count = func_027F58();
            sprintf(text, D_0021B0E0, count);
            func_0AF820(0x30, &label.left, 0.0f);
            func_0A9DB8(slot->color);
            y = func_1F42D0((float)(label.bottom - label.top) * 0.5f);
            y += label.top;
            func_0ABB60(func_0A9798(&label.left), y, text, 1.25f, 1.25f);
            break;
        }
    }
    func_0AA1C0();
}
