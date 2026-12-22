/* RAC5 role
 * Symbol: func_0B2338
 * Name: DrawLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: high
 * Behavior: Draws the level select menu unless the global disable byte is
 *   set. It draws the title and the button texts, the list D_00276FC0, and for
 *   the selected entry a text made of two counters, the name of the level and
 *   a message that depends on the kind of the entry found by func_01A4D0; a
 *   message of kind 2 is shown in a scrolling panel. When the picture set is
 *   loaded it draws the background picture and one small picture per listed
 *   level, and for the current level three shaded triangles from its slot to
 *   an enlarged picture whose position and size are interpolated by a counter.
 * Evidence: A neighbour function is the update of the same menu and uses the
 *   same list and counters. func_09CDF8 fills a rectangle from a table id,
 *   func_10F330 returns a text, func_09B8E8 draws an image, and D_001ACFE4 and
 *   D_001ACFE8 are the current value and the length of the interpolation. What
 *   the two numbers returned by func_025F20 and func_025F00 count is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0B2338; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0B2338 */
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

extern unsigned char D_001AD078;
extern int D_001AD07C;
extern int D_001ACFEC;
extern void *D_001ACFF4;
extern unsigned short D_001ACFC4;
extern unsigned short D_001ACFC8;
extern unsigned short D_001ACFCC;
extern unsigned short D_001ACFD0;
extern unsigned short D_001ACFB4;
extern unsigned short D_001ACFB8;
extern unsigned short D_001ACFBC;
extern unsigned short D_001ACFC0;
extern int D_001ACFD4;
extern int D_001ACFD8;
extern int D_001ACFDC;
extern int D_001ACFE0;
extern int D_001ACFE4;
extern int D_001ACFE8;
extern Slot D_001AD020[];
extern List D_00276FC0;
extern TextPanel D_00277068;
extern PictureSet *D_002770BC;
extern char D_001C79F8[];
extern char D_001C7A00[];

extern Item *func_0A9458(void *list);
extern void func_0A94B0(void *list);
extern void func_09D198(int id, unsigned int color, float depth);
extern int func_09CDF8(unsigned int id, Rect *rect, float depth);
extern char *func_10F330(int id);
extern void func_098248(short x, short y, char *text, float sx, float sy);
extern void func_0997E8(short x, short y, char *text, float sx, float sy);
extern int func_096D10(Rect *rect);
extern int func_096D40(Rect *rect);
extern void func_098E80(short x, short y, char *text);
extern void func_099590(short x, short y, char *text);
extern void func_097AF0(void);
extern void func_097798(void);
extern int func_025F00(int index);
extern int func_025F20(unsigned int index);
extern void func_09BC40(int icon, Rect *rect, unsigned int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_09B8E8(void *image, short x, short y, unsigned short width, unsigned short height, int color);
extern char *func_10EDC8(int id, int a);
extern Entry *func_01A4D0(int group);
extern void func_099BF0(TextPanel *panel);
extern void func_0949C0(void);
extern void func_08FBC8(int a);

static inline int Blend(int from, int to)
{
    return from + (to - from) * D_001ACFE4 / D_001ACFE8;
}

void func_0B2338(void)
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

    if (D_001AD078)
        return;
    item = func_0A9458(&D_00276FC0);
    func_09D198(0x32, 0xFFFFFFFF, 0.0f);
    func_09CDF8(0x1F4, &rect, 0.0f);
    func_098248(rect.x, rect.bottom, func_10F330(0x223), 0.75f, 0.75f);
    func_09CDF8(0x1F3, &rect, 0.0f);
    func_0997E8(rect.right, rect.bottom, func_10F330(0x1CA), 0.75f, 0.75f);
    func_09CDF8(0x1F0, &rect, 0.0f);
    func_098E80(func_096D10(&rect), rect.bottom, func_10F330(0x24E));
    func_097AF0();
    func_097798();
    func_0A94B0(&D_00276FC0);
    if (item != 0) {
        total = func_025F00(item->id);
        if (total != 0) {
            done = func_025F20(item->id);
            func_09CDF8(0x1F2, &rect, 0.0f);
            func_09BC40(7, &rect, 0xFFFFFFFF);
            sprintf(text, D_001C79F8, done, total);
            func_09CDF8(0x1F1, &rect, 0.0f);
            func_098E80(func_096D10(&rect), func_096D40(&rect), text);
        }
    }
    if (D_001ACFEC != 0)
        func_09B8E8(D_001ACFF4, D_001ACFC4, D_001ACFC8, D_001ACFCC, D_001ACFD0, D_001AD07C);
    if (item != 0) {
        func_09CDF8(0x1EB, &rect, 0.0f);
        scrolls = 0;
        func_099590(rect.right, rect.bottom, func_10EDC8(item->id, 0));
        entry = func_01A4D0(item->id);
        if (entry != 0) {
            switch (entry->kind) {
            case 1:
                string = D_001C7A00;
                break;
            case 2:
                scrolls = 1;
                string = func_10F330(entry->text);
                break;
            case 3:
                string = func_10F330(0x307);
                break;
            default:
                string = func_10F330(0x308);
                break;
            }
        } else {
            string = func_10F330(0x308);
        }
        if (scrolls) {
            D_00277068.text = string;
            func_099BF0(&D_00277068);
        } else {
            func_09CDF8(0x1EE, &rect, 0.0f);
            func_098E80(func_096D10(&rect), func_096D40(&rect), string);
        }
    }
    set = D_002770BC;
    if (set != 0) {
        if (set->pictures[0].image != 0)
            func_09B8E8(set->pictures[0].image, D_001ACFB4, D_001ACFB8, D_001ACFBC, D_001ACFC0, D_001AD07C);
        selected = -1;
        for (i = 0; i < D_00276FC0.count; i++) {
            int slot = D_00276FC0.items[i]->id - 1;
            void *image = set->pictures[D_001AD020[slot].picture].image;

            if (image != 0) {
                if (slot == D_001ACFE0)
                    selected = slot;
                else
                    func_09B8E8(image, D_001AD020[slot].x, D_001AD020[slot].y, D_001AD020[slot].size, D_001AD020[slot].size, D_001AD07C);
            }
        }
        if (selected != -1) {
            short x = Blend(D_001AD020[selected].x, D_001ACFD4);
            unsigned int y = Blend(D_001AD020[selected].y, D_001ACFD8);
            unsigned int size = Blend(D_001AD020[selected].size, D_001ACFDC);

            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0949C0)(D_001AD020[selected].x, D_001AD020[selected].y, 0x30FFFFFF, x, y - size / 4, 0x00FFFFFF, x, y - size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0949C0)(D_001AD020[selected].x, D_001AD020[selected].y, 0x30FFFFFF, x, y - size / 8, 0xFFFFFFFF, x, y + size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0949C0)(D_001AD020[selected].x, D_001AD020[selected].y, 0x30FFFFFF, x, y + size / 4, 0x00FFFFFF, x, y + size / 8, 0xFFFFFFFF);
            func_08FBC8(9);
            func_09B8E8(set->pictures[D_001AD020[selected].picture].image, x, y, size, size, D_001AD07C);
        }
    }
}
