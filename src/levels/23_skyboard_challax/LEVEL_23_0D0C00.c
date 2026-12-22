/* RAC5 role
 * Symbol: func_0D0C00
 * Name: DrawMenuRing
 * Kind: descriptive
 * Subsystem: HUD / Ring menu
 * Confidence: high
 * Behavior: Draws the visible entries of a ring menu. For each entry it asks
 *   for the rectangles, draws the background icon and up to three part icons
 *   with their tint, and for the selected part also prints the value and the
 *   item name; a missing part gets a placeholder sprite. It stops after four
 *   or five entries, or after the visible count when fewer than four entries
 *   exist.
 * Evidence: func_0CFFA0 gives the first slot, func_0D0710 fills the
 *   rectangles, func_0A42C0 draws the icons, and func_0A0630 and func_0A1500
 *   print strings from func_123C28. The meaning of the three parts is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0D0C00; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0D0C00 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

typedef struct {
    int id;
    int icon;
    int part_icon1;
    int part_icon2;
    int part_icon3;
    unsigned int color;
    unsigned int part_color1;
    unsigned int part_color2;
    unsigned int part_color3;
    int kind;
    int item1;
    int item2;
    int item3;
    int value1;
    int value2;
    int value3;
} Entry;

typedef struct {
    Entry *entries;
    unsigned int count;
    unsigned int visible;
    int selected;
    int field_10;
    int part;
    char pad18[0xB8];
    unsigned short scissor[1];
} Menu;

extern char D_001E7D68[];

extern void func_0CFFA0(int count, int visible, int selected, int *first, int *last);
extern int func_0D0030(Menu *menu, unsigned int count, unsigned int slots);
extern void func_09FE98(unsigned short *values);
extern void func_0D0710(Menu *menu, unsigned int slot, Rect *back, unsigned int *color, Rect *part1, Rect *part2, Rect *part3,
                        Rect *badge, Rect *empty1, Rect *empty2, Rect *empty3);
extern unsigned int func_0CFCA8(Menu *menu, Entry *entry, int part, unsigned int color);
extern void func_0A42C0(int icon, Rect *rect, unsigned int color);
extern void func_09FE18(void);
extern int func_0A5478(unsigned int id, Rect *out, float value);
extern char *func_123C28(int key);
extern int sprintf(char *out, const char *format, ...);
extern void func_0A0630(short x, short y, char *text);
extern int func_0D1488(Menu *menu);
extern int func_09F3F0(Rect *rect);
extern int func_09F420(Rect *rect);
extern int *func_022AD8(unsigned int index);
extern void func_0A1500(short x, short y, char *text);
extern int func_0A53C8(unsigned int index, int enable);
extern void func_0A6170(int id, int align, int x, int y, float scale_x, float scale_y, unsigned int color, float skew_x, float skew_y);

static __inline__ unsigned int Tint(unsigned int color, unsigned int tint)
{
    return ((((color >> 24 & 0xFF) * ((tint >> 24 & 0xFF) + 1)) >> 8) << 24)
        | ((((color >> 16 & 0xFF) * ((tint >> 16 & 0xFF) + 1)) >> 8) << 16)
        | ((((color >> 8 & 0xFF) * ((tint >> 8 & 0xFF) + 1)) >> 8) << 8)
        | (((color & 0xFF) * ((tint & 0xFF) + 1)) >> 8);
}

static __inline__ void DrawSprite(int id, int align, int x, int y)
{
    func_0A6170(id, align, x, y, 1.0f, 1.0f, 0xFFFFFFFF, 0.0f, 0.0f);
}

static __inline__ unsigned int WrapIndex(unsigned int *index, unsigned int count)
{
    if (*index >= count) {
        *index = 0;
        return 0;
    }
    return *index;
}

void func_0D0C00(Menu *menu)
{
    Rect back, part1, part2, part3, badge, empty1, empty2, empty3;
    Rect line;
    char text[0x80];
    int first;
    int last;
    unsigned int color;
    unsigned int index;
    int slot;
    int first_slot;
    int drawn;
    int done;
    Entry *entry;
    unsigned int shade;

    if (menu->count != 0) {
        first = 0;
        last = menu->count;
        func_0CFFA0(menu->count, menu->visible, menu->selected, &first, &last);
        done = 0;
        drawn = 0;
        first_slot = func_0D0030(menu, menu->count, 4);
        func_09FE98(menu->scissor);
        slot = first_slot;
        index = first;
        do {
            entry = menu->entries + index;
            func_0D0710(menu, slot, &back, &color, &part1, &part2, &part3, &badge, &empty1, &empty2, &empty3);
            if (entry->kind != 1) {
                shade = (menu->entries + menu->selected == entry) ? color : 0xFF808080;
                func_0A42C0(entry->icon, &back, Tint(shade, entry->color));
                if (entry->part_icon1 != 0) {
                    shade = func_0CFCA8(menu, entry, 0, color);
                    func_0A42C0(entry->part_icon1, &part1, Tint(shade, entry->part_color1));
                    if (index == menu->selected && menu->part == 0) {
                        func_09FE18();
                        func_0A5478(0x222, &line, 0.0f);
                        sprintf(text, D_001E7D68, func_123C28(0x1EE), entry->value1);
                        func_0A0630(line.left, line.bottom, text);
                        func_0A5478(0x225, &line, 0.0f);
                        if (func_0D1488(menu) == 0)
                            func_0A1500(func_09F3F0(&line), line.bottom, func_123C28(func_022AD8(entry->item1)[2]));
                        func_09FE98(menu->scissor);
                    }
                } else {
                    func_0A53C8(0x556, 1);
                    DrawSprite(0x556, 1, func_09F3F0(&empty1), func_09F420(&empty1));
                    func_0A53C8(0x556, 0);
                }
                if (entry->part_icon2 != 0) {
                    shade = func_0CFCA8(menu, entry, 1, color);
                    func_0A42C0(entry->part_icon2, &part2, Tint(shade, entry->part_color2));
                    if (index == menu->selected && menu->part == 1) {
                        func_09FE18();
                        func_0A5478(0x222, &line, 0.0f);
                        sprintf(text, D_001E7D68, func_123C28(0x1EE), entry->value2);
                        func_0A0630(line.left, line.bottom, text);
                        func_0A5478(0x225, &line, 0.0f);
                        func_0A1500(func_09F3F0(&line), line.bottom, func_123C28(func_022AD8(entry->item2)[2]));
                        func_09FE98(menu->scissor);
                    }
                } else {
                    func_0A53C8(0x557, 1);
                    DrawSprite(0x557, 1, func_09F3F0(&empty2), func_09F420(&empty2));
                    func_0A53C8(0x557, 0);
                }
                if (entry->part_icon3 != 0) {
                    shade = func_0CFCA8(menu, entry, 2, color);
                    func_0A42C0(entry->part_icon3, &part3, Tint(shade, entry->part_color3));
                    if (index == menu->selected && menu->part == 2) {
                        func_09FE18();
                        func_0A5478(0x222, &line, 0.0f);
                        sprintf(text, D_001E7D68, func_123C28(0x1EE), entry->value3);
                        func_0A0630(line.left, line.bottom, text);
                        func_0A5478(0x225, &line, 0.0f);
                        func_0A1500(func_09F3F0(&line), line.bottom, func_123C28(func_022AD8(entry->item3)[2]));
                        func_09FE98(menu->scissor);
                    }
                } else {
                    func_0A53C8(0x558, 1);
                    DrawSprite(0x558, 1, func_09F3F0(&empty3), func_09F420(&empty3));
                    func_0A53C8(0x558, 0);
                }
                func_0A53C8(0x553, 1);
                DrawSprite(0x553, 1, func_09F3F0(&badge), func_09F420(&badge));
                func_0A53C8(0x553, 0);
                func_09FE18();
            }
            func_0A53C8(0x559, 1);
            drawn++;
            DrawSprite(0x559, 0, 0, 0);
            func_0A53C8(0x559, 0);
            if (menu->count == 4) {
                if (drawn > 4)
                    done = 1;
            } else if (menu->count < 4 && (unsigned int)drawn >= menu->visible) {
                done = 1;
            } else if (drawn > 4) {
                done = 1;
            }
            index++;
            slot++;
            index = WrapIndex(&index, menu->count);
        } while (!done);
    }
}
