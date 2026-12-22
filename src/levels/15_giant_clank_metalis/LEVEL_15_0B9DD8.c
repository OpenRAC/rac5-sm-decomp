/* RAC5 role
 * Symbol: func_0B9DD8
 * Name: UpdateListSlide
 * Kind: descriptive
 * Subsystem: Menu / List selection
 * Confidence: medium
 * Behavior: Advances the slide animation of a scrolling list. An empty list
 *   enters state -2; state 1 hands the input flags to func_0B9BC0; states 2
 *   and 3 move the slide offset down or up by one step until it passes its
 *   limit, then make the pending selection current, return to state 1 and set
 *   the offset from the item width and the step. Returns 1 unless the state is
 *   0.
 * Evidence: func_08EFD0 and func_088FA8 decode and measure the rectangles of
 *   the table entries 0x230 and 0x21F; only the first width is used. The
 *   caller LEVEL_01:0x0D1838 passes the list, a pad word and its flags. The
 *   names of the states and of the two table entries are not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0B9DD8, LEVEL_21.REL + 0x0B9DD8; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0B9DD8 */
typedef struct List {
    char pad_00[4];
    unsigned int count;
    char pad_08[4];
    int cursor;
    int selection;
    int step;
    char pad_18[0xC];
    float slide_step;
    float slide_limit;
    float slide;
    char pad_30[0x98];
    int state;
} List;

extern int func_08EFD0(unsigned int id, int *out, float scale);
extern int func_088FA8(int *rect);
extern int func_0B9BC0(List *list, int flags, int mode);

int func_0B9DD8(List *list, int flags, int mode)
{
    int rect[4];
    int width;

    if (list->count == 0) {
        list->state = -2;
    }
    func_08EFD0(0x230, rect, 0.0f);
    width = func_088FA8(rect);
    func_08EFD0(0x21F, rect, 0.0f);
    func_088FA8(rect);
    switch (list->state) {
    case -2:
    case -1:
    case 0:
        break;
    case 1:
        func_0B9BC0(list, flags, mode);
        break;
    case 3:
        list->slide += list->slide_step;
        if (list->slide > list->slide_limit) {
            list->state = 1;
            list->cursor = list->selection;
            list->slide = -width * list->step;
        }
        break;
    case 2:
        list->slide -= list->slide_step;
        if (list->slide < -list->slide_limit) {
            list->state = 1;
            list->cursor = list->selection;
            list->slide = -width * list->step;
        }
        break;
    }
    return list->state != 0;
}
