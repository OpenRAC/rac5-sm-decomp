/* RAC5 role
 * Symbol: func_0B9F20
 * Name: GetMenuRingSlotLayout
 * Kind: descriptive
 * Subsystem: HUD / Ring menu
 * Confidence: high
 * Behavior: Gives the rectangles and the color for one slot of the ring
 *   menu. The stored rectangles of the background, the three parts, the badge
 *   and the three empty parts are moved by the distance of the slot from the
 *   selected one and by the scroll offset. The color is white, except for the
 *   picked slot, which gets a blended highlight color. Slots after the fifth
 *   get the full screen for the background and the first two parts and nothing
 *   else.
 * Evidence: The menu drawing function at LEVEL_01:0x0D9DD0 calls it for
 *   every visible entry and draws icons in the returned rectangles.
 *   func_0B94F0 returns the selected slot and func_093380 reads the color of
 *   the blends D_001516B0 and D_001516D8. The game also compares a copy of the
 *   scroll offset with zero without using the result; the helper that stands
 *   for it here is inferred from that comparison only.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0B9F20, LEVEL_21.REL + 0x0B9F20; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0B9F20 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

typedef struct {
    char pad00[4];
    unsigned int count;
    char pad08[0x20];
    float time;
    float scroll;
    float spacing;
    char pad34[4];
    Rect back;
    Rect part1;
    Rect part2;
    Rect part3;
    Rect badge;
    Rect empty1;
    Rect empty2;
    Rect empty3;
    char padB8[0x10];
    int state;
} Menu;

typedef struct Blend Blend;

extern Blend D_001516B0;
extern Blend D_001516D8;

extern unsigned int func_0B94F0(Menu *menu);
extern unsigned int func_093380(Blend *blend);

static __inline__ void Shift(Rect *rect, int offset)
{
    rect->left += offset;
    rect->right += offset;
}

static __inline__ float Share(float value, float low, float high)
{
    if (low > high) {
        float swap = low;

        low = high;
        high = swap;
    }
    if (value < 0.0f)
        value = -value;
    if (value != 0.0f)
        value = value / high;
    return value;
}

static __inline__ int IsPickState(Menu *menu)
{
    return menu->state == 2 || menu->state == 3;
}

void func_0B9F20(Menu *menu, unsigned int slot, Rect *back, unsigned int *color, Rect *part1, Rect *part2, Rect *part3,
                 Rect *badge, Rect *empty1, Rect *empty2, Rect *empty3)
{
    Rect back_rect;
    Rect part1_rect;
    Rect part2_rect;
    Rect part3_rect;
    Rect badge_rect;
    Rect empty1_rect;
    Rect empty2_rect;
    Rect empty3_rect;
    unsigned int selected;
    unsigned int wanted;
    int offset;
    int scroll;

    *color = 0xFFFFFFFF;
    back_rect = menu->back;
    part1_rect = menu->part1;
    part2_rect = menu->part2;
    part3_rect = menu->part3;
    badge_rect = menu->badge;
    empty1_rect = menu->empty1;
    empty2_rect = menu->empty2;
    empty3_rect = menu->empty3;
    if (slot >= 5) {
        back_rect.left = 0;
        back_rect.top = 0;
        back_rect.right = 480;
        back_rect.bottom = 272;
        *back = back_rect;
        *part1 = back_rect;
        *part2 = back_rect;
        return;
    }
    selected = func_0B94F0(menu);
    offset = 0;
    if (slot != selected)
        offset = (int)((float)(int)(slot - selected) * menu->spacing);
    scroll = (int)menu->scroll;
    Shift(&back_rect, offset);
    Shift(&part1_rect, offset);
    Shift(&part2_rect, offset);
    Shift(&part3_rect, offset);
    Shift(&badge_rect, offset);
    Shift(&empty1_rect, offset);
    Shift(&empty2_rect, offset);
    Shift(&empty3_rect, offset);
    Shift(&back_rect, scroll);
    Shift(&part1_rect, scroll);
    Shift(&part2_rect, scroll);
    Shift(&part3_rect, scroll);
    Shift(&badge_rect, scroll);
    Shift(&empty1_rect, scroll);
    Shift(&empty2_rect, scroll);
    Shift(&empty3_rect, scroll);
    if (!IsPickState(menu)) {
        if (selected == slot && menu->state == 1)
            *color = func_093380(&D_001516D8);
    } else {
        wanted = selected;
        if (menu->count == 2)
            wanted = slot != 1;
        if (slot == wanted) {
            /* How far the ring is between two slots. Nobody reads the result, but the game still copies the
               scroll offset here and compares the copy with zero. */
            Share(menu->scroll, -menu->spacing, menu->spacing);
            if (menu->time == 0.0f)
                menu->time = 1.0f;
            *color = func_093380(&D_001516B0);
        }
    }
    *back = back_rect;
    *part1 = part1_rect;
    *part2 = part2_rect;
    *part3 = part3_rect;
    *badge = badge_rect;
    *empty1 = empty1_rect;
    *empty2 = empty2_rect;
    *empty3 = empty3_rect;
}
