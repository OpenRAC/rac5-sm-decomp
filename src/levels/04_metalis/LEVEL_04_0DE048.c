/* RAC5 role
 * Symbol: func_0DE048
 * Name: List_GetEntryRect
 * Kind: inferred
 * Subsystem: HUD / Scrolling list
 * Confidence: medium
 * Behavior: Gives the screen rectangle of one entry of a scrolling list and,
 *   for the selected one, its blended color. An index past the count gets the
 *   whole 480 x 272 screen. Other entries get the closed box moved by their
 *   distance from the middle entry and by the scroll. While the list moves
 *   (mode 2 or 3) the entry that becomes the selected one gets a box between
 *   the closed and the open one by a smooth step of the scroll; at rest the
 *   middle entry gets the open box, and its color only in mode 1. The color
 *   stays 0xFFFFFFFF for all others.
 * Evidence: func_0AD9A8 gives the height of a rectangle and func_0B8068
 *   mixes two packed colors by a factor. 3t^2 - 2t^3 is the easing used, with
 *   ends at 0.0001 and 0.999. What the list shows is not visible here.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0DE048; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0DE048 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

typedef struct {
    int field_00;
    unsigned int visible_04;
    unsigned int count_08;
    char pad_0C[0x0C];
    int gap_18;
    char pad_1C[4];
    float length_20;
    float scroll_24;
    char pad_28[4];
    Rect closed_2C;
    Rect open_3C;
    int mode_4C;
} List;

extern char D_00215EF0[];
extern char D_00215F18[];

extern int func_0AD9A8(Rect *rect);
extern unsigned int func_0B8068(void *color);

static __inline__ int Ease(float t, const int *from, const int *to)
{
    float square;

    if (t <= 0.0001f) {
        return *from;
    }
    if (t >= 0.999f) {
        return *to;
    }
    square = t * t;
    return (int)((float)(*to - *from) * (square * -2.0f * t + square * 3.0f)) + *from;
}

static __inline__ void SetRect(Rect *rect, int left, int top, int right, int bottom)
{
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

void func_0DE048(List *list, unsigned int index, Rect *out, unsigned int *color)
{
    Rect rect;
    unsigned int middle;
    int offset;

    *color = 0xFFFFFFFF;
    rect = list->closed_2C;
    if (index >= list->count_08) {
        SetRect(&rect, 0, 0, 480, 272);
        *out = rect;
        return;
    }
    middle = list->count_08 / 2;
    offset = 0;
    if (index != middle) {
        int rows = index - middle;

        offset = rows * (func_0AD9A8(&list->closed_2C) + list->gap_18);
    }
    rect.top += offset;
    rect.bottom += offset;
    rect.top += (int)list->scroll_24;
    rect.bottom += (int)list->scroll_24;
    if (list->mode_4C != 2 && list->mode_4C != 3) {
        if (middle == index) {
            rect = list->open_3C;
            if (list->mode_4C == 1) {
                *color = func_0B8068(D_00215F18);
            }
        }
    } else {
        unsigned int selected = middle;

        if (list->visible_04 == 2) {
            selected = index != 1;
        } else if (list->visible_04 >= 3) {
            if (list->mode_4C == 3) {
                selected--;
            } else if (list->mode_4C == 2) {
                selected++;
            }
        }
        if (index == selected) {
            float scroll = list->scroll_24;
            float t;
            Rect eased;

            if (scroll < 0.0f) {
                scroll = -scroll;
            }
            if (list->length_20 == 0.0f) {
                list->length_20 = 1.0f;
            }
            t = scroll / list->length_20;
            if (t > 1.0f) {
                t = 1.0f;
            }
            eased.left = Ease(t, &rect.left, &list->open_3C.left);
            eased.right = Ease(t, &rect.right, &list->open_3C.right);
            eased.top = Ease(t, &rect.top, &list->open_3C.top);
            eased.bottom = Ease(t, &rect.bottom, &list->open_3C.bottom);
            rect = eased;
            *color = func_0B8068(D_00215EF0);
        }
    }
    *out = rect;
}
