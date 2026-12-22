/* RAC5 role
 * Symbol: func_0A6628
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
 *   the numbers from D_001AA860 and func_0260C8, and func_09CDF8 with
 *   GetCenterX gives the centre of the rectangle. The meaning of the slot
 *   kinds is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0A6628; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0A6628 */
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

extern struct StatusSlot D_001AA938[];
extern struct ScreenConfig *D_001A1AB4;
extern float D_001AAA18[];
extern int D_001AA860[];
extern const char D_001C6E80[];
extern const char D_001C6E88[];
extern const char D_001C6E90[];

extern int func_0A3D48(int index);
extern void func_097540(int, float *);
extern void func_09D198(int, unsigned int, float);
extern void func_09BBC8(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_097360(int);
extern void func_0997E8(short, short, const char *, float, float);
extern int func_025E60(void);
extern int func_0260C8(void);
extern int func_09CDF8(unsigned int id, int *out, float v);
extern unsigned int func_196D18(float input);
extern int func_096D10(int *value);
extern void func_099138(short, short, const char *, float, float);
extern void func_097798(void);

void func_0A6628(int index)
{
    struct StatusSlot *slot;
    char text[256];
    struct Rect label;
    float scale;
    short x;
    int resource;
    int count;
    int y;

    func_097540(index, (float *)func_0A3D48(1));
    slot = &D_001AA938[index];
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
    func_09D198(7, slot->color, 0.0f);
    scale = D_001AAA18[index] * 0.8f + 1.0f;
    func_09BBC8(7, 458, 18, (unsigned short)(int)(scale * 28.0f),
                (unsigned short)(int)(scale * 22.0f), slot->color);
    if (D_001AA860[index] > 9999999) {
        sprintf(text, D_001C6E80, 9999999);
        x = 437;
    } else {
        sprintf(text, D_001C6E88, D_001AA860[index]);
    }
    func_097360(slot->color);
    func_0997E8(x, 16, text, 0.75f, 0.75f);

    if (func_025E60()) {
        resource = D_001A1AB4->resource;
        switch (resource) {
        case 15:
        case 21:
        case 22:
        case 23:
            break;
        default:
            count = func_0260C8();
            sprintf(text, D_001C6E90, count);
            func_09CDF8(0x30, &label.left, 0.0f);
            func_097360(slot->color);
            y = func_196D18((float)(label.bottom - label.top) * 0.5f);
            y += label.top;
            func_099138(func_096D10(&label.left), y, text, 1.25f, 1.25f);
            break;
        }
    }
    func_097798();
}
