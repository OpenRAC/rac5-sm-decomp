/* RAC5 role
 * Symbol: func_0B1C10
 * Name: DrawLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: high
 * Behavior: Draws the level select menu unless the global disable byte is
 *   set. It draws the title and the button texts, the list D_00277140, and for
 *   the selected entry a text made of two counters, the name of the level and
 *   a message that depends on the kind of the entry found by func_01A1D0; a
 *   message of kind 2 is shown in a scrolling panel. When the picture set is
 *   loaded it draws the background picture and one small picture per listed
 *   level, and for the current level three shaded triangles from its slot to
 *   an enlarged picture whose position and size are interpolated by a counter.
 * Evidence: A neighbour function is the update of the same menu and uses the
 *   same list and counters. func_09C688 fills a rectangle from a table id,
 *   func_10F9D0 returns a text, func_09B178 draws an image, and D_001AE164 and
 *   D_001AE168 are the current value and the length of the interpolation. What
 *   the two numbers returned by func_025AC8 and func_025AA8 count is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0B1C10; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0B1C10 */
typedef struct {
    int x;
    int y;
    int right;
    int bottom;
} Rect;

typedef struct {
    char pad_00[0xD0];
    int id;
} Item;

typedef struct {
    Item **items;
    unsigned int count;
} List;

typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short size;
    unsigned short picture;
} Slot;

typedef struct {
    void *image;
    int pad_04;
} Picture;

typedef struct {
    char pad_00[0x10];
    Picture pictures[1];
} PictureSet;

typedef struct {
    char pad_00[0x14];
    char *text;
} TextPanel;

typedef struct {
    int pad_00;
    int text;
    int pad_08;
    int kind;
} Entry;

extern unsigned char D_001AE1F8;
extern int D_001AE1FC;
extern int D_001AE16C;
extern void *D_001AE174;
extern unsigned short D_001AE144;
extern unsigned short D_001AE148;
extern unsigned short D_001AE14C;
extern unsigned short D_001AE150;
extern unsigned short D_001AE134;
extern unsigned short D_001AE138;
extern unsigned short D_001AE13C;
extern unsigned short D_001AE140;
extern int D_001AE154;
extern int D_001AE158;
extern int D_001AE15C;
extern int D_001AE160;
extern int D_001AE164;
extern int D_001AE168;
extern Slot D_001AE1A0[];
extern List D_00277140;
extern TextPanel D_002771E8;
extern PictureSet *D_0027723C;
extern char D_001C8BF8[];
extern char D_001C8C00[];

extern Item *func_0A8D30(void *list);
extern void func_0A8D88(void *list);
extern void func_09CA28(int id, unsigned int color, float depth);
extern int func_09C688(unsigned int id, Rect *rect, float depth);
extern char *func_10F9D0(int id);
extern void func_097AD8(short x, short y, char *text, float sx, float sy);
extern void func_099078(short x, short y, char *text, float sx, float sy);
extern int func_0965A0(Rect *rect);
extern int func_0965D0(Rect *rect);
extern void func_098710(short x, short y, char *text);
extern void func_098E20(short x, short y, char *text);
extern void func_097380(void);
extern void func_097028(void);
extern int func_025AA8(int index);
extern int func_025AC8(unsigned int index);
extern void func_09B4D0(int icon, Rect *rect, unsigned int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_09B178(void *image, short x, short y, unsigned short width, unsigned short height, int color);
extern char *func_10F468(int id, int a);
extern Entry *func_01A1D0(int group);
extern void func_099480(TextPanel *panel);
extern void func_094250(void);
extern void func_08F460(int a);

static inline int Blend(int from, int to)
{
    return from + (to - from) * D_001AE164 / D_001AE168;
}

void func_0B1C10(void)
{
    Rect rect;
    char text[32];
    Item *item;
    int total;
    int done;
    Entry *entry;
    char *string;
    int scrolls;
    PictureSet *set;
    int selected;
    unsigned int i;

    if (D_001AE1F8)
        return;
    item = func_0A8D30(&D_00277140);
    func_09CA28(0x32, 0xFFFFFFFF, 0.0f);
    func_09C688(0x1F4, &rect, 0.0f);
    func_097AD8(rect.x, rect.bottom, func_10F9D0(0x223), 0.75f, 0.75f);
    func_09C688(0x1F3, &rect, 0.0f);
    func_099078(rect.right, rect.bottom, func_10F9D0(0x1CA), 0.75f, 0.75f);
    func_09C688(0x1F0, &rect, 0.0f);
    func_098710(func_0965A0(&rect), rect.bottom, func_10F9D0(0x24E));
    func_097380();
    func_097028();
    func_0A8D88(&D_00277140);
    if (item != 0) {
        total = func_025AA8(item->id);
        if (total != 0) {
            done = func_025AC8(item->id);
            func_09C688(0x1F2, &rect, 0.0f);
            func_09B4D0(7, &rect, 0xFFFFFFFF);
            sprintf(text, D_001C8BF8, done, total);
            func_09C688(0x1F1, &rect, 0.0f);
            func_098710(func_0965A0(&rect), func_0965D0(&rect), text);
        }
    }
    if (D_001AE16C != 0)
        func_09B178(D_001AE174, D_001AE144, D_001AE148, D_001AE14C, D_001AE150, D_001AE1FC);
    if (item != 0) {
        func_09C688(0x1EB, &rect, 0.0f);
        scrolls = 0;
        func_098E20(rect.right, rect.bottom, func_10F468(item->id, 0));
        entry = func_01A1D0(item->id);
        if (entry != 0) {
            switch (entry->kind) {
            case 1:
                string = D_001C8C00;
                break;
            case 2:
                scrolls = 1;
                string = func_10F9D0(entry->text);
                break;
            case 3:
                string = func_10F9D0(0x307);
                break;
            default:
                string = func_10F9D0(0x308);
                break;
            }
        } else {
            string = func_10F9D0(0x308);
        }
        if (scrolls) {
            D_002771E8.text = string;
            func_099480(&D_002771E8);
        } else {
            func_09C688(0x1EE, &rect, 0.0f);
            func_098710(func_0965A0(&rect), func_0965D0(&rect), string);
        }
    }
    set = D_0027723C;
    if (set != 0) {
        if (set->pictures[0].image != 0)
            func_09B178(set->pictures[0].image, D_001AE134, D_001AE138, D_001AE13C, D_001AE140, D_001AE1FC);
        selected = -1;
        for (i = 0; i < D_00277140.count; i++) {
            int slot = D_00277140.items[i]->id - 1;
            void *image = set->pictures[D_001AE1A0[slot].picture].image;

            if (image != 0) {
                if (slot == D_001AE160)
                    selected = slot;
                else
                    func_09B178(image, D_001AE1A0[slot].x, D_001AE1A0[slot].y, D_001AE1A0[slot].size, D_001AE1A0[slot].size, D_001AE1FC);
            }
        }
        if (selected != -1) {
            short x = Blend(D_001AE1A0[selected].x, D_001AE154);
            unsigned int y = Blend(D_001AE1A0[selected].y, D_001AE158);
            unsigned int size = Blend(D_001AE1A0[selected].size, D_001AE15C);

            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_094250)(D_001AE1A0[selected].x, D_001AE1A0[selected].y, 0x30FFFFFF, x, y - size / 4, 0x00FFFFFF, x, y - size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_094250)(D_001AE1A0[selected].x, D_001AE1A0[selected].y, 0x30FFFFFF, x, y - size / 8, 0xFFFFFFFF, x, y + size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_094250)(D_001AE1A0[selected].x, D_001AE1A0[selected].y, 0x30FFFFFF, x, y + size / 4, 0x00FFFFFF, x, y + size / 8, 0xFFFFFFFF);
            func_08F460(9);
            func_09B178(set->pictures[D_001AE1A0[selected].picture].image, x, y, size, size, D_001AE1FC);
        }
    }
}
