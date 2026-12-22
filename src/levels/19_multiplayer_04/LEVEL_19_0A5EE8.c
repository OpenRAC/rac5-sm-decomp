/* RAC5 role
 * Symbol: func_0A5EE8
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
 *   the numbers from D_001AB9E0 and func_025C70, and func_09C688 with
 *   GetCenterX gives the centre of the rectangle. The meaning of the slot
 *   kinds is not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0A5EE8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0A5EE8 */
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

extern struct StatusSlot D_001ABAB8[];
extern struct ScreenConfig *D_001A2C34;
extern float D_001ABB98[];
extern int D_001AB9E0[];
extern const char D_001C8080[];
extern const char D_001C8088[];
extern const char D_001C8090[];

extern int func_0A35C0(int index);
extern void func_096DD0(int, float *);
extern void func_09CA28(int, unsigned int, float);
extern void func_09B458(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_096BF0(int);
extern void func_099078(short, short, const char *, float, float);
extern int func_025A08(void);
extern int func_025C70(void);
extern int func_09C688(unsigned int id, int *out, float v);
extern unsigned int func_197EE0(float input);
extern int func_0965A0(int *value);
extern void func_0989C8(short, short, const char *, float, float);
extern void func_097028(void);

void func_0A5EE8(int index)
{
    struct StatusSlot *slot;
    char text[256];
    struct Rect label;
    float scale;
    short x;
    int resource;
    int count;
    int y;

    func_096DD0(index, (float *)func_0A35C0(1));
    slot = &D_001ABAB8[index];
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
    func_09CA28(7, slot->color, 0.0f);
    scale = D_001ABB98[index] * 0.8f + 1.0f;
    func_09B458(7, 458, 18, (unsigned short)(int)(scale * 28.0f),
                (unsigned short)(int)(scale * 22.0f), slot->color);
    if (D_001AB9E0[index] > 9999999) {
        sprintf(text, D_001C8080, 9999999);
        x = 437;
    } else {
        sprintf(text, D_001C8088, D_001AB9E0[index]);
    }
    func_096BF0(slot->color);
    func_099078(x, 16, text, 0.75f, 0.75f);

    if (func_025A08()) {
        resource = D_001A2C34->resource;
        switch (resource) {
        case 15:
        case 21:
        case 22:
        case 23:
            break;
        default:
            count = func_025C70();
            sprintf(text, D_001C8090, count);
            func_09C688(0x30, &label.left, 0.0f);
            func_096BF0(slot->color);
            y = func_197EE0((float)(label.bottom - label.top) * 0.5f);
            y += label.top;
            func_0989C8(func_0965A0(&label.left), y, text, 1.25f, 1.25f);
            break;
        }
    }
    func_097028();
}
