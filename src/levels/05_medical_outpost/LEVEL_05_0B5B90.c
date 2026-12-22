/* RAC5 role
 * Symbol: func_0B5B90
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
 *   the numbers from D_001EBB60 and func_027468, and func_0ACCC8 with
 *   GetCenterX gives the centre of the rectangle. The meaning of the slot
 *   kinds is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0B5B90; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0B5B90 */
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

extern struct StatusSlot D_001EBC38[];
extern struct ScreenConfig *D_001E332C;
extern float D_001EBD18[];
extern int D_001EBB60[];
extern const char D_00201050[];
extern const char D_00201058[];
extern const char D_00201060[];

extern int func_0B3428(int index);
extern void func_0A7440(int, float *);
extern void func_0AD068(int, unsigned int, float);
extern void func_0ABA98(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_0A7260(int);
extern void func_0A96B8(short, short, const char *, float, float);
extern int func_0270A8(void);
extern int func_027468(void);
extern int func_0ACCC8(unsigned int id, int *out, float v);
extern unsigned int func_1DA670(float input);
extern int func_0A6C40(int *value);
extern void func_0A9008(short, short, const char *, float, float);
extern void func_0A7668(void);

void func_0B5B90(int index)
{
    struct StatusSlot *slot;
    char text[256];
    struct Rect label;
    float scale;
    short x;
    int resource;
    int count;
    int y;

    func_0A7440(index, (float *)func_0B3428(1));
    slot = &D_001EBC38[index];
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
    func_0AD068(7, slot->color, 0.0f);
    scale = D_001EBD18[index] * 0.8f + 1.0f;
    func_0ABA98(7, 458, 18, (unsigned short)(int)(scale * 28.0f),
                (unsigned short)(int)(scale * 22.0f), slot->color);
    if (D_001EBB60[index] > 9999999) {
        sprintf(text, D_00201050, 9999999);
        x = 437;
    } else {
        sprintf(text, D_00201058, D_001EBB60[index]);
    }
    func_0A7260(slot->color);
    func_0A96B8(x, 16, text, 0.75f, 0.75f);

    if (func_0270A8()) {
        resource = D_001E332C->resource;
        switch (resource) {
        case 15:
        case 21:
        case 22:
        case 23:
            break;
        default:
            count = func_027468();
            sprintf(text, D_00201060, count);
            func_0ACCC8(0x30, &label.left, 0.0f);
            func_0A7260(slot->color);
            y = func_1DA670((float)(label.bottom - label.top) * 0.5f);
            y += label.top;
            func_0A9008(func_0A6C40(&label.left), y, text, 1.25f, 1.25f);
            break;
        }
    }
    func_0A7668();
}
