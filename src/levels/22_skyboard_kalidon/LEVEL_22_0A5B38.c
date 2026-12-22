/* RAC5 role
 * Symbol: func_0A5B38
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
 *   the numbers from D_0015BB60 and func_022E38, and func_09CD18 with
 *   GetCenterX gives the centre of the rectangle. The meaning of the slot
 *   kinds is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0A5B38; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0A5B38 */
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

extern struct StatusSlot D_0015BC38[];
extern struct ScreenConfig *D_0015332C;
extern float D_0015BD18[];
extern int D_0015BB60[];
extern const char D_0016F5D0[];
extern const char D_0016F5D8[];
extern const char D_0016F5E0[];

extern int func_0A3460(int index);
extern void func_097490(int, float *);
extern void func_09D0B8(int, unsigned int, float);
extern void func_09BAE8(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_0972B0(int);
extern void func_099708(short, short, const char *, float, float);
extern int func_022B28(void);
extern int func_022E38(void);
extern int func_09CD18(unsigned int id, int *out, float v);
extern unsigned int func_14A630(float input);
extern int func_096C90(int *value);
extern void func_099058(short, short, const char *, float, float);
extern void func_0976B8(void);

void func_0A5B38(int index)
{
    struct StatusSlot *slot;
    char text[256];
    struct Rect label;
    float scale;
    short x;
    int resource;
    int count;
    int y;

    func_097490(index, (float *)func_0A3460(1));
    slot = &D_0015BC38[index];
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
    func_09D0B8(7, slot->color, 0.0f);
    scale = D_0015BD18[index] * 0.8f + 1.0f;
    func_09BAE8(7, 458, 18, (unsigned short)(int)(scale * 28.0f),
                (unsigned short)(int)(scale * 22.0f), slot->color);
    if (D_0015BB60[index] > 9999999) {
        sprintf(text, D_0016F5D0, 9999999);
        x = 437;
    } else {
        sprintf(text, D_0016F5D8, D_0015BB60[index]);
    }
    func_0972B0(slot->color);
    func_099708(x, 16, text, 0.75f, 0.75f);

    if (func_022B28()) {
        resource = D_0015332C->resource;
        switch (resource) {
        case 15:
        case 21:
        case 22:
        case 23:
            break;
        default:
            count = func_022E38();
            sprintf(text, D_0016F5E0, count);
            func_09CD18(0x30, &label.left, 0.0f);
            func_0972B0(slot->color);
            y = func_14A630((float)(label.bottom - label.top) * 0.5f);
            y += label.top;
            func_099058(func_096C90(&label.left), y, text, 1.25f, 1.25f);
            break;
        }
    }
    func_0976B8();
}
