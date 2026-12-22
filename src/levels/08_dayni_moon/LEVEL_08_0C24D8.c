/* RAC5 role
 * Symbol: func_0C24D8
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
 *   the numbers from D_002456A0 and func_028C78, and func_0B9040 with
 *   GetCenterX gives the centre of the rectangle. The meaning of the slot
 *   kinds is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0C24D8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0C24D8 */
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

extern struct StatusSlot D_00245778[];
extern struct ScreenConfig *D_0023CB2C;
extern float D_00245858[];
extern int D_002456A0[];
extern const char D_0025BDD0[];
extern const char D_0025BDD8[];
extern const char D_0025BDE0[];

extern int func_0BFC40(int index);
extern void func_0B37B8(int, float *);
extern void func_0B93E0(int, unsigned int, float);
extern void func_0B7E10(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_0B35D8(int);
extern void func_0B5A30(short, short, const char *, float, float);
extern int func_0288B8(void);
extern int func_028C78(void);
extern int func_0B9040(unsigned int id, int *out, float v);
extern unsigned int func_233E00(float input);
extern int func_0B2F78(int *value);
extern void func_0B5380(short, short, const char *, float, float);
extern void func_0B39E0(void);

void func_0C24D8(int index)
{
    struct StatusSlot *slot;
    char text[256];
    struct Rect label;
    float scale;
    short x;
    int resource;
    int count;
    int y;

    func_0B37B8(index, (float *)func_0BFC40(1));
    slot = &D_00245778[index];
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
    func_0B93E0(7, slot->color, 0.0f);
    scale = D_00245858[index] * 0.8f + 1.0f;
    func_0B7E10(7, 458, 18, (unsigned short)(int)(scale * 28.0f),
                (unsigned short)(int)(scale * 22.0f), slot->color);
    if (D_002456A0[index] > 9999999) {
        sprintf(text, D_0025BDD0, 9999999);
        x = 437;
    } else {
        sprintf(text, D_0025BDD8, D_002456A0[index]);
    }
    func_0B35D8(slot->color);
    func_0B5A30(x, 16, text, 0.75f, 0.75f);

    if (func_0288B8()) {
        resource = D_0023CB2C->resource;
        switch (resource) {
        case 15:
        case 21:
        case 22:
        case 23:
            break;
        default:
            count = func_028C78();
            sprintf(text, D_0025BDE0, count);
            func_0B9040(0x30, &label.left, 0.0f);
            func_0B35D8(slot->color);
            y = func_233E00((float)(label.bottom - label.top) * 0.5f);
            y += label.top;
            func_0B5380(func_0B2F78(&label.left), y, text, 1.25f, 1.25f);
            break;
        }
    }
    func_0B39E0();
}
