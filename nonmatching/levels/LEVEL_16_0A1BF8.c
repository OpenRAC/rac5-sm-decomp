/* LEVEL_16:0x0A1BF8 retained candidate.
 * The pinned compiler links 680 of 724 bytes in LEVEL_16 and differs
 * from +0x00 at the stack frame allocation. Compare the bounds-copy and
 * slot lifetimes with the accepted LEVEL_01 routine before retrying.
 */
/* LEVEL_16:0x0A1BF8. Updates one HUD text slot and returns the selected
 * display mode. The LEVEL_01:0x0B3290 form shares the three size cases.
 */
typedef struct HudBounds {
    int x0, y0, x1, y1;
} HudBounds;

typedef struct HudTextSlot {
    HudBounds bounds;
    short x_offset, y_offset;
    const char *text;
    int fields18[2];
    unsigned int flags;
    unsigned char field24;
    unsigned char size_class;
    unsigned char fields26[0x2e];
} HudTextSlot;

extern HudTextSlot D_00275E50[];
extern HudBounds D_00275F38[];
extern const char *D_001AA318[];
extern float D_001AA320[];
extern int D_001AA350[], D_001AA358[];

extern int func_09CDF8(unsigned int id, HudBounds *bounds, float initial);
extern int GetCenterX__17HUD_BoundingBox16(int *bounds)
    __asm__("func_096D10");
extern int func_096D40(char *bounds);
extern int func_096D70(int *bounds);
extern int func_096E28(int *bounds);
extern void func_099AD0(HudTextSlot *slot, short x, short y, short width,
                        short height, int color);
extern void func_09A358(float x, float y, HudTextSlot *slot);
extern int MCPFONT_FontStringPixelLength__FPCc(void *text)
    __asm__("func_097F68");

int func_0A1BF8(int index, const char *text)
{
    HudBounds base;
    HudBounds *bounds = &D_00275F38[index];
    HudTextSlot *slot;
    unsigned int *flags;
    float *scale;
    int mode;
    short x, y, width, height;

    func_09CDF8(0x6d, bounds, 0.0f);
    func_09CDF8(0x73, &base, 0.0f);
    bounds->x0 = base.x0;
    bounds->x1 = base.x1;

    slot = &D_00275E50[index];
    mode = 2;
    x = GetCenterX__17HUD_BoundingBox16(&bounds->x0);
    y = func_096D40((char *)bounds);
    width = func_096D70(&bounds->x0);
    height = func_096E28(&bounds->x0);
    func_099AD0(slot, x, y, width, height, 0x60402020);

    flags = &slot->flags;
    slot->text = D_001AA318[index];
    scale = &D_001AA320[index];
    *flags |= 0x60;
    func_09A358(*scale, *scale, slot);
    if (slot->size_class < 2) {
        mode = 0;
        *flags |= 3;
        D_001AA350[index] = MCPFONT_FontStringPixelLength__FPCc((void *)text);
    } else if (slot->size_class < 3) {
        mode = 0;
    } else {
        func_09CDF8(0x6e, bounds, 0.0f);
        bounds->x0 = base.x0;
        bounds->x1 = base.x1;
        slot->bounds = *bounds;
        func_09A358(*scale, *scale, slot);
        if (slot->size_class < 4) {
            mode = 1;
        } else {
            func_09CDF8(0x6f, bounds, 0.0f);
            bounds->x0 = base.x0;
            bounds->x1 = base.x1;
            slot->bounds = *bounds;
        }
    }
    D_001AA358[index] = func_096E28(&D_00275F38[index].x0);
    D_00275E50[index].flags &= ~0x60u;
    return mode;
}
