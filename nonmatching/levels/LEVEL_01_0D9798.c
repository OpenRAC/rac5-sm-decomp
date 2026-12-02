/* USA LEVEL_01:0x0D9798. Updates a list slide using the measured rectangle width and item stride.
   Pinned build: 332/328 code bytes, 41 different words from +0x08, and 3 table differences.
   Confirm the rectangle and list helper contracts, then recheck saved registers and the float join. */
typedef struct {
    unsigned char unknown_00[4];
    unsigned int count;
    unsigned char unknown_08[4];
    int cursor;
    int selection;
    int stride;
    unsigned char unknown_18[0x0c];
    float slide_step;
    float slide_limit;
    float slide;
    unsigned char unknown_30[0x98];
    int state;
} List;

extern void func_0AE708(int id, float scale, int *bounds);
extern int func_0A86E0(int *bounds);
extern void func_0D9580(List *list, int flags, int mode);

int func_0D9798(List *list, int flags, int mode)
{
    int bounds[4];
    int width;

    if (list->count == 0)
        list->state = -2;

    func_0AE708(0x230, 0.0f, bounds);
    width = func_0A86E0(bounds);
    func_0AE708(0x21f, 0.0f, bounds);
    func_0A86E0(bounds);

    switch (list->state) {
    case -2:
    case -1:
    case 0:
        break;
    case 1:
        func_0D9580(list, flags, mode);
        break;
    case 3:
        list->slide += list->slide_step;
        if (list->slide_limit < list->slide)
            goto finish_slide;
        break;
    case 2:
        list->slide -= list->slide_step;
        if (list->slide < -list->slide_limit)
            goto finish_slide;
        break;
    }

    return list->state != 0;

finish_slide:
    list->state = 1;
    list->cursor = list->selection;
    list->slide = (float)(int)((0u - (unsigned int)width) * (unsigned int)list->stride);
    return list->state != 0;
}
