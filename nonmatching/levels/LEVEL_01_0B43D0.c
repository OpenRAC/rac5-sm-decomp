/* USA LEVEL_01.REL [0x0B43D0, 0x0B48E8).
 * pinned/gnu-ee-trial. Linked body 1140 B, retail body 1304 B.
 * 320 differing words, first difference +0x0.
 * -quiet -O2 -G0. 20 reviewed placements.
 * Review the four-aligned 16-byte snapshot copy and the duplicated icon paths before
 * retrying their source shape.
 */
struct Rect {
    int left, top, right, bottom;
};

struct Widget {
    struct Rect bounds;
    char pad_10[0x44];
};

struct Fade {
    int elapsed;
    float width_scale;
    float height_scale;
    signed char done;
};

extern struct Widget D_00327B50[];
extern const struct Rect D_00327BF8[];
extern const struct Rect D_00327C38[];
extern struct Fade D_00327C60[];

extern unsigned int D_001FC2C0[];
extern unsigned int D_001FC2C8[];
extern float D_001FC2E0[];
extern int D_001FC2E8[];
extern int D_001FC2F0[];
extern unsigned int D_001FC310[];
extern unsigned int D_001FC318[];

extern float *func_0B4E68(unsigned int);
extern void func_0A8E80(int, float *);
extern int func_0B3230(void);
extern void func_0A9018(void);
extern void func_0A9400(void);
extern void func_0A8CA0(unsigned int);
extern int func_0A8680(const struct Rect *);
extern int func_0A86E0(const struct Rect *);
extern int func_0A86B0(const struct Rect *);
extern void func_0ABC68(struct Rect *, float, float);
extern void func_0AF400(int, int, int, int, unsigned int, float, float, float, float);
extern void func_0A9038(void);

void func_0B43D0(int index)
{
    struct Fade *fade;
    struct Rect *rect;
    struct Rect saved;
    int vertical_offset;
    int half_height;

    func_0A8E80(index, func_0B4E68(5));
    if (D_001FC2C0[index] == 0)
        return;

    fade = &D_00327C60[index];
    if (fade->done == -1)
        return;

    vertical_offset = func_0B3230();
    func_0A9018();
    func_0A9400();
    func_0A8CA0((D_001FC2C8[index] & 0xffffffu) |
                ((2 * D_001FC2C0[index] - 1) << 24));
    rect = &D_00327B50[index].bounds;
    saved = *rect;
    half_height = (int)((float)D_001FC318[index] * (1.0f - fade->height_scale)) >> 1;
    rect->bottom += vertical_offset - half_height;
    rect->top += vertical_offset + half_height;

    if (D_001FC310[index] == 0) {
        const struct Rect *bounds = &D_00327C38[index];
        const struct Rect *icons = &D_00327BF8[index];
        int center = func_0A8680(bounds);
        int half_width = func_0A86E0(bounds) >> 1;
        int y;

        rect->left = (int)((float)center - (float)half_width * fade->width_scale);
        center = func_0A8680(bounds);
        half_width = func_0A86E0(bounds) >> 1;
        rect->right = (int)((float)center + (float)half_width * fade->width_scale);
        func_0ABC68(rect, D_001FC2E0[index], D_001FC2E0[index]);
        y = func_0A86B0(icons);
        func_0AF400(D_001FC2E8[index], 1, rect->left, y + vertical_offset, 0xffffffffu,
                    1.0f, fade->height_scale, 0.0f, 0.0f);
        y = func_0A86B0(icons);
        func_0AF400(D_001FC2F0[index], 1, rect->right - 1, y + vertical_offset, 0xffffffffu,
                    1.0f, fade->height_scale, 0.0f, 0.0f);
    } else {
        const struct Rect *bounds = &D_00327C38[index];
        short center = (short)func_0A8680(bounds);
        int half_width = (int)((float)((D_001FC310[index] >> 1) + 4) * fade->width_scale);
        int y;

        rect->left = center - half_width;
        rect->right = center + half_width;
        func_0ABC68(rect, D_001FC2E0[index], D_001FC2E0[index]);
        y = func_0A86B0(bounds);
        func_0AF400(D_001FC2E8[index], 1, rect->left, y + vertical_offset, 0xffffffffu,
                    1.0f, fade->height_scale, 0.0f, 0.0f);
        y = func_0A86B0(bounds);
        func_0AF400(D_001FC2F0[index], 1, rect->right - 1, y + vertical_offset, 0xffffffffu,
                    1.0f, fade->height_scale, 0.0f, 0.0f);
    }

    func_0A9038();
    *rect = saved;
}
