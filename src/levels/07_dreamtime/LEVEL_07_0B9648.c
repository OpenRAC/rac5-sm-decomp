/* RAC5 role
 * Symbol: func_0B9648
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
 *   the numbers from D_00210AE0 and func_0289B0, and func_0B0708 with
 *   GetCenterX gives the centre of the rectangle. The meaning of the slot
 *   kinds is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0B9648; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0B9648 */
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

extern struct StatusSlot D_00210BB8[];
extern struct ScreenConfig *D_002082AC;
extern float D_00210C98[];
extern int D_00210AE0[];
extern const char D_00226E50[];
extern const char D_00226E58[];
extern const char D_00226E60[];

extern int func_0B6EC8(int index);
extern void func_0AAE80(int, float *);
extern void func_0B0AA8(int, unsigned int, float);
extern void func_0AF4D8(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_0AACA0(int);
extern void func_0AD0F8(short, short, const char *, float, float);
extern int func_0285F0(void);
extern int func_0289B0(void);
extern int func_0B0708(unsigned int id, int *out, float v);
extern unsigned int func_1FF5F0(float input);
extern int func_0AA680(int *value);
extern void func_0ACA48(short, short, const char *, float, float);
extern void func_0AB0A8(void);

void func_0B9648(int index)
{
    struct StatusSlot *slot;
    char text[256];
    struct Rect label;
    float scale;
    short x;
    int resource;
    int count;
    int y;

    func_0AAE80(index, (float *)func_0B6EC8(1));
    slot = &D_00210BB8[index];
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
    func_0B0AA8(7, slot->color, 0.0f);
    scale = D_00210C98[index] * 0.8f + 1.0f;
    func_0AF4D8(7, 458, 18, (unsigned short)(int)(scale * 28.0f),
                (unsigned short)(int)(scale * 22.0f), slot->color);
    if (D_00210AE0[index] > 9999999) {
        sprintf(text, D_00226E50, 9999999);
        x = 437;
    } else {
        sprintf(text, D_00226E58, D_00210AE0[index]);
    }
    func_0AACA0(slot->color);
    func_0AD0F8(x, 16, text, 0.75f, 0.75f);

    if (func_0285F0()) {
        resource = D_002082AC->resource;
        switch (resource) {
        case 15:
        case 21:
        case 22:
        case 23:
            break;
        default:
            count = func_0289B0();
            sprintf(text, D_00226E60, count);
            func_0B0708(0x30, &label.left, 0.0f);
            func_0AACA0(slot->color);
            y = func_1FF5F0((float)(label.bottom - label.top) * 0.5f);
            y += label.top;
            func_0ACA48(func_0AA680(&label.left), y, text, 1.25f, 1.25f);
            break;
        }
    }
    func_0AB0A8();
}
