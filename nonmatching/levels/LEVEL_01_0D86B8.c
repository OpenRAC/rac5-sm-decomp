/* USA LEVEL_01:0x0D86B8. Advances a list's cursor or completes its slide.
   Pinned build: 208/204 code bytes, 18 different words from +0x30, and 3 table differences.
   Revisit the floating-point condition join and the common state reload. */
typedef struct {
    unsigned char *items;
    unsigned int count;
    unsigned char unknown_08[4];
    int cursor;
    int selection;
    unsigned char unknown_14[8];
    float slide_step;
    float slide_limit;
    float slide;
    unsigned char unknown_28[0x24];
    int state;
} List;

extern int func_0D85B8(List *list, int flags);

int func_0D86B8(char *record, int flags)
{
    List *list = (List *)record;

    if (list->count == 0)
        list->state = -2;

    switch (list->state) {
    case -2:
    case -1:
    case 0:
        break;
    case 1:
        func_0D85B8(list, flags);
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
    list->slide = 0.0f;
    return list->state != 0;
}
