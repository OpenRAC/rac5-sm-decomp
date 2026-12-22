/* RAC5 role
 * Symbol: func_0B1EE8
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
 *   the numbers from D_001EB6E0 and func_026C00, and func_0A8ED8 with
 *   GetCenterX gives the centre of the rectangle. The meaning of the slot
 *   kinds is not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0B1EE8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0B1EE8 */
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

extern struct StatusSlot D_001EB7B8[];
extern struct ScreenConfig *D_001E2EAC;
extern float D_001EB898[];
extern int D_001EB6E0[];
extern const char D_00200FD0[];
extern const char D_00200FD8[];
extern const char D_00200FE0[];

extern int func_0AF6A8(int index);
extern void func_0A3650(int, float *);
extern void func_0A9278(int, unsigned int, float);
extern void func_0A7CA8(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_0A3470(int);
extern void func_0A58C8(short, short, const char *, float, float);
extern int func_026840(void);
extern int func_026C00(void);
extern int func_0A8ED8(unsigned int id, int *out, float v);
extern unsigned int func_1DA1C0(float input);
extern int func_0A2E50(int *value);
extern void func_0A5218(short, short, const char *, float, float);
extern void func_0A3878(void);

void func_0B1EE8(int index)
{
    struct StatusSlot *slot;
    char text[256];
    struct Rect label;
    float scale;
    short x;
    int resource;
    int count;
    int y;

    func_0A3650(index, (float *)func_0AF6A8(1));
    slot = &D_001EB7B8[index];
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
    func_0A9278(7, slot->color, 0.0f);
    scale = D_001EB898[index] * 0.8f + 1.0f;
    func_0A7CA8(7, 458, 18, (unsigned short)(int)(scale * 28.0f),
                (unsigned short)(int)(scale * 22.0f), slot->color);
    if (D_001EB6E0[index] > 9999999) {
        sprintf(text, D_00200FD0, 9999999);
        x = 437;
    } else {
        sprintf(text, D_00200FD8, D_001EB6E0[index]);
    }
    func_0A3470(slot->color);
    func_0A58C8(x, 16, text, 0.75f, 0.75f);

    if (func_026840()) {
        resource = D_001E2EAC->resource;
        switch (resource) {
        case 15:
        case 21:
        case 22:
        case 23:
            break;
        default:
            count = func_026C00();
            sprintf(text, D_00200FE0, count);
            func_0A8ED8(0x30, &label.left, 0.0f);
            func_0A3470(slot->color);
            y = func_1DA1C0((float)(label.bottom - label.top) * 0.5f);
            y += label.top;
            func_0A5218(func_0A2E50(&label.left), y, text, 1.25f, 1.25f);
            break;
        }
    }
    func_0A3878();
}
