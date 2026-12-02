/* USA LEVEL_01.REL [0x0B75E8, 0x0B7854).
 * pinned/gnu-ee-trial. Linked body 620 B, retail body 620 B.
 * 10 differing words, first difference +0x1A0.
 * -quiet -O2 -G0. 20 reviewed placements.
 * Recover placement of the third format address and its neighboring resource
 * comparisons. The explicit exclusion-range alternative changed the branch layout and
 * moved an import.
 */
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
};

extern struct StatusSlot D_001FC8B8[];
extern struct ScreenConfig *D_001F3FAC;
extern float D_001FC998[];
extern int D_001FC7E0[];
extern const char D_00212150[];
extern const char D_00212158[];
extern const char D_00212160[];

extern float *func_0B4E68(int);
extern void func_0A8E80(int, float *);
extern void func_0AEAA8(int, unsigned int, float);
extern void func_0AD4D8(int, short, short, unsigned short, unsigned short, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_0A8CA0(int);
extern void func_0AB0F8(short, short, const char *, float, float);
extern int func_028290(void);
extern int func_028650(void);
extern int func_0AE708(int, void *, float);
extern int func_1EB278(float);
extern int func_0A8680(void *);
extern void func_0AAA48(short, short, const char *, float, float);
extern void func_0A90A8(void);

void func_0B75E8(int index)
{
    struct StatusSlot *slot;
    char text[256];
    struct Rect label;
    float scale;
    short x;
    int resource;
    int y;

    func_0A8E80(index, func_0B4E68(1));
    slot = &D_001FC8B8[index];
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
    func_0AEAA8(7, slot->color, 0.0f);
    scale = D_001FC998[index] * 0.8f + 1.0f;
    func_0AD4D8(7, 458, 18, (unsigned short)(int)(scale * 28.0f),
                (unsigned short)(int)(scale * 22.0f), slot->color);
    if (D_001FC7E0[index] > 9999999) {
        sprintf(text, D_00212150, 9999999);
        x = 437;
    } else {
        sprintf(text, D_00212158, D_001FC7E0[index]);
    }
    func_0A8CA0(slot->color);
    func_0AB0F8(x, 16, text, 0.75f, 0.75f);

    if (func_028290()) {
        resource = D_001F3FAC->resource;
        switch (resource) {
        case 15:
        case 21:
        case 22:
        case 23:
            break;
        default:
            sprintf(text, D_00212160, func_028650());
            func_0AE708(0x30, &label, 0.0f);
            func_0A8CA0(slot->color);
            y = func_1EB278((float)(label.bottom - label.top) * 0.5f);
            y += label.top;
            func_0AAA48(func_0A8680(&label), y, text, 1.25f, 1.25f);
            break;
        }
    }
    func_0A90A8();
}
