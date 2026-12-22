/* RAC5 role
 * Symbol: func_0A5B50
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
 *   the numbers from D_0019DE60 and func_025A48, and func_09C2F0 with
 *   GetCenterX gives the centre of the rectangle. The meaning of the slot
 *   kinds is not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0A5B50; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0A5B50 */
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

extern struct StatusSlot D_0019DF38[];
extern struct ScreenConfig *D_001950B4;
extern float D_0019E018[];
extern int D_0019DE60[];
extern const char D_001BA300[];
extern const char D_001BA308[];
extern const char D_001BA310[];

extern int func_0A3228(int index);
extern void func_096A38(int, float *);
extern void func_09C690(int, unsigned int, float);
extern void func_09B0C0(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_096858(int);
extern void func_098CE0(short, short, const char *, float, float);
extern int func_0257E0(void);
extern int func_025A48(void);
extern int func_09C2F0(unsigned int id, int *out, float v);
extern unsigned int func_18A360(float input);
extern int func_096208(int *value);
extern void func_098630(short, short, const char *, float, float);
extern void func_096C90(void);

void func_0A5B50(int index)
{
    struct StatusSlot *slot;
    char text[256];
    struct Rect label;
    float scale;
    short x;
    int resource;
    int count;
    int y;

    func_096A38(index, (float *)func_0A3228(1));
    slot = &D_0019DF38[index];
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
    func_09C690(7, slot->color, 0.0f);
    scale = D_0019E018[index] * 0.8f + 1.0f;
    func_09B0C0(7, 458, 18, (unsigned short)(int)(scale * 28.0f),
                (unsigned short)(int)(scale * 22.0f), slot->color);
    if (D_0019DE60[index] > 9999999) {
        sprintf(text, D_001BA300, 9999999);
        x = 437;
    } else {
        sprintf(text, D_001BA308, D_0019DE60[index]);
    }
    func_096858(slot->color);
    func_098CE0(x, 16, text, 0.75f, 0.75f);

    if (func_0257E0()) {
        resource = D_001950B4->resource;
        switch (resource) {
        case 15:
        case 21:
        case 22:
        case 23:
            break;
        default:
            count = func_025A48();
            sprintf(text, D_001BA310, count);
            func_09C2F0(0x30, &label.left, 0.0f);
            func_096858(slot->color);
            y = func_18A360((float)(label.bottom - label.top) * 0.5f);
            y += label.top;
            func_098630(func_096208(&label.left), y, text, 1.25f, 1.25f);
            break;
        }
    }
    func_096C90();
}
