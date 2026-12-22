/* RAC5 role
 * Symbol: func_0B73D0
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
 *   the numbers from D_00214E60 and func_028530, and func_0AE488 with
 *   GetCenterX gives the centre of the rectangle. The meaning of the slot
 *   kinds is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0B73D0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0B73D0 */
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

extern struct StatusSlot D_00214F38[];
extern struct ScreenConfig *D_0020C62C;
extern float D_00215018[];
extern int D_00214E60[];
extern const char D_0022B050[];
extern const char D_0022B058[];
extern const char D_0022B060[];

extern int func_0B4C50(int index);
extern void func_0A8C00(int, float *);
extern void func_0AE828(int, unsigned int, float);
extern void func_0AD258(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_0A8A20(int);
extern void func_0AAE78(short, short, const char *, float, float);
extern int func_028170(void);
extern int func_028530(void);
extern int func_0AE488(unsigned int id, int *out, float v);
extern unsigned int func_203908(float input);
extern int func_0A8400(int *value);
extern void func_0AA7C8(short, short, const char *, float, float);
extern void func_0A8E28(void);

void func_0B73D0(int index)
{
    struct StatusSlot *slot;
    char text[256];
    struct Rect label;
    float scale;
    short x;
    int resource;
    int count;
    int y;

    func_0A8C00(index, (float *)func_0B4C50(1));
    slot = &D_00214F38[index];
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
    func_0AE828(7, slot->color, 0.0f);
    scale = D_00215018[index] * 0.8f + 1.0f;
    func_0AD258(7, 458, 18, (unsigned short)(int)(scale * 28.0f),
                (unsigned short)(int)(scale * 22.0f), slot->color);
    if (D_00214E60[index] > 9999999) {
        sprintf(text, D_0022B050, 9999999);
        x = 437;
    } else {
        sprintf(text, D_0022B058, D_00214E60[index]);
    }
    func_0A8A20(slot->color);
    func_0AAE78(x, 16, text, 0.75f, 0.75f);

    if (func_028170()) {
        resource = D_0020C62C->resource;
        switch (resource) {
        case 15:
        case 21:
        case 22:
        case 23:
            break;
        default:
            count = func_028530();
            sprintf(text, D_0022B060, count);
            func_0AE488(0x30, &label.left, 0.0f);
            func_0A8A20(slot->color);
            y = func_203908((float)(label.bottom - label.top) * 0.5f);
            y += label.top;
            func_0AA7C8(func_0A8400(&label.left), y, text, 1.25f, 1.25f);
            break;
        }
    }
    func_0A8E28();
}
