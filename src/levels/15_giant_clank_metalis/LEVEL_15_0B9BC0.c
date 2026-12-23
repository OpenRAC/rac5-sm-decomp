/* RAC5 role
 * Symbol: func_0B9BC0
 * Name: SelectNextListEntry
 * Kind: descriptive
 * Subsystem: Menu / List selection
 * Confidence: medium
 * Behavior: Starts a move of the selection of a list with three entries per
 *   row. The flag 0x80 moves to the left and 0x20 to the right; without one of
 *   them it returns 0. It walks over the columns and rows to the next used
 *   entry and adds the widths that it passes. Lists with fewer than four
 *   visible rows stop at their ends, longer ones wrap around. When an entry is
 *   found it stores the new row and column, the slide limit and the state 2 or
 *   3 and returns 1; otherwise it sets the limit to 0 and returns 0.
 * Evidence: The caller LEVEL_01:0x0D9798 slides the list in the states 2 and
 *   3 until the offset passes the limit and then makes the selection current.
 *   func_08EFD0 and func_088FA8 measure the table entries 0x230 and 0x21F. The
 *   third parameter is not read.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0B9BC0, LEVEL_21.REL + 0x0B9BC0; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0B9BC0 */
typedef struct {
    char pad00[8];
    int entries[3];
    char pad14[0x2C];
} Row;

typedef struct {
    Row *rows;
    unsigned int count;
    unsigned int visible;
    int cursor;
    int selection;
    int step;
    char pad18[0x10];
    float slide_limit;
    float slide;
    char pad30[0x98];
    int state;
} List;

extern int func_08EFD0(unsigned int id, int *out, float scale);
extern int func_088FA8(int *rect);

static __inline__ int GetDirection(int flags, int left, int right)
{
    if (flags & left)
        return -1;
    return (flags & right) != 0;
}

static __inline__ int IsFirst(int count)
{
    if (count == 0)
        return 1;
    return 0;
}

int func_0B9BC0(List *list, int flags, int mode)
{
    float distance = 0.0f;
    int direction = GetDirection(flags, 0x80, 0x20);

    if (direction != 0) {
        int rect[4];
        int width;
        int gap;
        int step;
        int row;
        unsigned int count;

        func_08EFD0(0x230, rect, 0.0f);
        width = func_088FA8(rect);
        func_08EFD0(0x21F, rect, 0.0f);
        gap = func_088FA8(rect);
        step = list->step;
        row = list->cursor;
        count = 0;
        do {
            Row *current = &list->rows[row];
            int found = 0;

            for (;;) {
                int entry;
                int passed;

                step += direction;
                if (step < 0) {
                    distance += width;
                    step = 2 - direction;
                    break;
                }
                if (step >= 3) {
                    distance += width;
                    step = -direction;
                    break;
                }
                if (step == 0)
                    entry = current->entries[0];
                else if (step == 1)
                    entry = current->entries[1];
                else
                    entry = current->entries[2];
                if (entry != 0) {
                    found = 1;
                    passed = IsFirst(count);
                } else {
                    passed = 1;
                }
                if (passed)
                    distance += width;
                if (found)
                    break;
            }
            if (found) {
                list->state = direction > 0 ? 2 : 3;
                list->selection = row;
                list->step = step;
                list->slide_limit = distance + list->slide * -direction;
                return 1;
            }
            distance += gap;
            row += direction;
            if (list->visible < 4) {
                if (row < 0 || row >= list->count)
                    break;
            } else {
                if (row < 0)
                    row = list->count - 1;
                else if (row >= list->count)
                    row = 0;
            }
        } while (++count < list->count);
        list->slide_limit = 0.0f;
    }
    return 0;
}
