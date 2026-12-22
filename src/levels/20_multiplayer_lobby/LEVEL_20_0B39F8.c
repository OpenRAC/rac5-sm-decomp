/* RAC5 role
 * Symbol: func_0B39F8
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
 * Evidence: func_0B2D98 gives the first slot, func_0B3508 fills the
 *   rectangles, func_086338 draws the icons, and func_0826A8 and func_083578
 *   print strings from func_0E2118. The meaning of the three parts is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0B39F8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0B39F8 */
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

extern char D_0012AB28[];

extern void func_0B2D98(int count, int visible, int selected, int *first, int *last);
extern int func_0B2E28(Menu *menu, unsigned int count, unsigned int slots);
extern void func_081F10(unsigned short *values);
extern void func_0B3508(Menu *menu, unsigned int slot, Rect *back, unsigned int *color, Rect *part1, Rect *part2, Rect *part3,
                        Rect *badge, Rect *empty1, Rect *empty2, Rect *empty3);
extern unsigned int func_0B2AA0(Menu *menu, Entry *entry, int part, unsigned int color);
extern void func_086338(int icon, Rect *rect, unsigned int color);
extern void func_081E90(void);
extern int func_0874F0(unsigned int id, Rect *out, float value);
extern char *func_0E2118(int key);
extern int sprintf(char *out, const char *format, ...);
extern void func_0826A8(short x, short y, char *text);
extern int func_0B4280(Menu *menu);
extern int func_081408(Rect *rect);
extern int func_081438(Rect *rect);
extern int *func_01F100(unsigned int index);
extern void func_083578(short x, short y, char *text);
extern int func_087440(unsigned int index, int enable);
extern void func_0881E8(int id, int align, int x, int y, float scale_x, float scale_y, unsigned int color, float skew_x, float skew_y);

static __inline__ unsigned int Tint(unsigned int color, unsigned int tint)
{
    return ((((color >> 24 & 0xFF) * ((tint >> 24 & 0xFF) + 1)) >> 8) << 24)
        | ((((color >> 16 & 0xFF) * ((tint >> 16 & 0xFF) + 1)) >> 8) << 16)
        | ((((color >> 8 & 0xFF) * ((tint >> 8 & 0xFF) + 1)) >> 8) << 8)
        | (((color & 0xFF) * ((tint & 0xFF) + 1)) >> 8);
}

static __inline__ void DrawSprite(int id, int align, int x, int y)
{
    func_0881E8(id, align, x, y, 1.0f, 1.0f, 0xFFFFFFFF, 0.0f, 0.0f);
}

static __inline__ unsigned int WrapIndex(unsigned int *index, unsigned int count)
{
    if (*index >= count) {
        *index = 0;
        return 0;
    }
    return *index;
}

void func_0B39F8(Menu *menu)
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
        func_0B2D98(menu->count, menu->visible, menu->selected, &first, &last);
        done = 0;
        drawn = 0;
        first_slot = func_0B2E28(menu, menu->count, 4);
        func_081F10(menu->scissor);
        slot = first_slot;
        index = first;
        do {
            entry = menu->entries + index;
            func_0B3508(menu, slot, &back, &color, &part1, &part2, &part3, &badge, &empty1, &empty2, &empty3);
            if (entry->kind != 1) {
                shade = (menu->entries + menu->selected == entry) ? color : 0xFF808080;
                func_086338(entry->icon, &back, Tint(shade, entry->color));
                if (entry->part_icon1 != 0) {
                    shade = func_0B2AA0(menu, entry, 0, color);
                    func_086338(entry->part_icon1, &part1, Tint(shade, entry->part_color1));
                    if (index == menu->selected && menu->part == 0) {
                        func_081E90();
                        func_0874F0(0x222, &line, 0.0f);
                        sprintf(text, D_0012AB28, func_0E2118(0x1EE), entry->value1);
                        func_0826A8(line.left, line.bottom, text);
                        func_0874F0(0x225, &line, 0.0f);
                        if (func_0B4280(menu) == 0)
                            func_083578(func_081408(&line), line.bottom, func_0E2118(func_01F100(entry->item1)[2]));
                        func_081F10(menu->scissor);
                    }
                } else {
                    func_087440(0x556, 1);
                    DrawSprite(0x556, 1, func_081408(&empty1), func_081438(&empty1));
                    func_087440(0x556, 0);
                }
                if (entry->part_icon2 != 0) {
                    shade = func_0B2AA0(menu, entry, 1, color);
                    func_086338(entry->part_icon2, &part2, Tint(shade, entry->part_color2));
                    if (index == menu->selected && menu->part == 1) {
                        func_081E90();
                        func_0874F0(0x222, &line, 0.0f);
                        sprintf(text, D_0012AB28, func_0E2118(0x1EE), entry->value2);
                        func_0826A8(line.left, line.bottom, text);
                        func_0874F0(0x225, &line, 0.0f);
                        func_083578(func_081408(&line), line.bottom, func_0E2118(func_01F100(entry->item2)[2]));
                        func_081F10(menu->scissor);
                    }
                } else {
                    func_087440(0x557, 1);
                    DrawSprite(0x557, 1, func_081408(&empty2), func_081438(&empty2));
                    func_087440(0x557, 0);
                }
                if (entry->part_icon3 != 0) {
                    shade = func_0B2AA0(menu, entry, 2, color);
                    func_086338(entry->part_icon3, &part3, Tint(shade, entry->part_color3));
                    if (index == menu->selected && menu->part == 2) {
                        func_081E90();
                        func_0874F0(0x222, &line, 0.0f);
                        sprintf(text, D_0012AB28, func_0E2118(0x1EE), entry->value3);
                        func_0826A8(line.left, line.bottom, text);
                        func_0874F0(0x225, &line, 0.0f);
                        func_083578(func_081408(&line), line.bottom, func_0E2118(func_01F100(entry->item3)[2]));
                        func_081F10(menu->scissor);
                    }
                } else {
                    func_087440(0x558, 1);
                    DrawSprite(0x558, 1, func_081408(&empty3), func_081438(&empty3));
                    func_087440(0x558, 0);
                }
                func_087440(0x553, 1);
                DrawSprite(0x553, 1, func_081408(&badge), func_081438(&badge));
                func_087440(0x553, 0);
                func_081E90();
            }
            func_087440(0x559, 1);
            drawn++;
            DrawSprite(0x559, 0, 0, 0);
            func_087440(0x559, 0);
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
