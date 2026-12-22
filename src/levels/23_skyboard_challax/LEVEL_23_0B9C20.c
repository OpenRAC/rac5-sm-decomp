/* RAC5 role
 * Symbol: func_0B9C20
 * Name: DrawLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: high
 * Behavior: Draws the level select menu unless the global disable byte is
 *   set. It draws the title and the button texts, the list D_002FA4C0, and for
 *   the selected entry a text made of two counters, the name of the level and
 *   a message that depends on the kind of the entry found by func_01A970; a
 *   message of kind 2 is shown in a scrolling panel. When the picture set is
 *   loaded it draws the background picture and one small picture per listed
 *   level, and for the current level three shaded triangles from its slot to
 *   an enlarged picture whose position and size are interpolated by a counter.
 * Evidence: A neighbour function is the update of the same menu and uses the
 *   same list and counters. func_0A5478 fills a rectangle from a table id,
 *   func_123C28 returns a text, func_0A3F68 draws an image, and D_001D236C and
 *   D_001D2370 are the current value and the length of the interpolation. What
 *   the two numbers returned by func_026080 and func_026060 count is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0B9C20; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0B9C20 */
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

extern unsigned char D_001D2400;
extern int D_001D2404;
extern int D_001D2374;
extern void *D_001D237C;
extern unsigned short D_001D234C;
extern unsigned short D_001D2350;
extern unsigned short D_001D2354;
extern unsigned short D_001D2358;
extern unsigned short D_001D233C;
extern unsigned short D_001D2340;
extern unsigned short D_001D2344;
extern unsigned short D_001D2348;
extern int D_001D235C;
extern int D_001D2360;
extern int D_001D2364;
extern int D_001D2368;
extern int D_001D236C;
extern int D_001D2370;
extern Slot D_001D23A8[];
extern List D_002FA4C0;
extern TextPanel D_002FA568;
extern PictureSet *D_002FA5BC;
extern char D_001E5E38[];
extern char D_001E5E40[];

extern Item *func_0B11A0(void *list);
extern void func_0B11F8(void *list);
extern void func_0A5818(int id, unsigned int color, float depth);
extern int func_0A5478(unsigned int id, Rect *rect, float depth);
extern char *func_123C28(int id);
extern void func_0A08C8(short x, short y, char *text, float sx, float sy);
extern void func_0A1E68(short x, short y, char *text, float sx, float sy);
extern int func_09F3F0(Rect *rect);
extern int func_09F420(Rect *rect);
extern void func_0A1500(short x, short y, char *text);
extern void func_0A1C10(short x, short y, char *text);
extern void func_0A0170(void);
extern void func_09FE18(void);
extern int func_026060(int index);
extern int func_026080(unsigned int index);
extern void func_0A42C0(int icon, Rect *rect, unsigned int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_0A3F68(void *image, short x, short y, unsigned short width, unsigned short height, int color);
extern char *func_1236C0(int id, int a);
extern Entry *func_01A970(int group);
extern void func_0A2270(TextPanel *panel);
extern void func_09C590(void);
extern void func_097650(int a);

static inline int Blend(int from, int to)
{
    return from + (to - from) * D_001D236C / D_001D2370;
}

void func_0B9C20(void)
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

    if (D_001D2400)
        return;
    item = func_0B11A0(&D_002FA4C0);
    func_0A5818(0x32, 0xFFFFFFFF, 0.0f);
    func_0A5478(0x1F4, &rect, 0.0f);
    func_0A08C8(rect.x, rect.bottom, func_123C28(0x223), 0.75f, 0.75f);
    func_0A5478(0x1F3, &rect, 0.0f);
    func_0A1E68(rect.right, rect.bottom, func_123C28(0x1CA), 0.75f, 0.75f);
    func_0A5478(0x1F0, &rect, 0.0f);
    func_0A1500(func_09F3F0(&rect), rect.bottom, func_123C28(0x24E));
    func_0A0170();
    func_09FE18();
    func_0B11F8(&D_002FA4C0);
    if (item != 0) {
        total = func_026060(item->id);
        if (total != 0) {
            done = func_026080(item->id);
            func_0A5478(0x1F2, &rect, 0.0f);
            func_0A42C0(7, &rect, 0xFFFFFFFF);
            sprintf(text, D_001E5E38, done, total);
            func_0A5478(0x1F1, &rect, 0.0f);
            func_0A1500(func_09F3F0(&rect), func_09F420(&rect), text);
        }
    }
    if (D_001D2374 != 0)
        func_0A3F68(D_001D237C, D_001D234C, D_001D2350, D_001D2354, D_001D2358, D_001D2404);
    if (item != 0) {
        func_0A5478(0x1EB, &rect, 0.0f);
        scrolls = 0;
        func_0A1C10(rect.right, rect.bottom, func_1236C0(item->id, 0));
        entry = func_01A970(item->id);
        if (entry != 0) {
            switch (entry->kind) {
            case 1:
                string = D_001E5E40;
                break;
            case 2:
                scrolls = 1;
                string = func_123C28(entry->text);
                break;
            case 3:
                string = func_123C28(0x307);
                break;
            default:
                string = func_123C28(0x308);
                break;
            }
        } else {
            string = func_123C28(0x308);
        }
        if (scrolls) {
            D_002FA568.text = string;
            func_0A2270(&D_002FA568);
        } else {
            func_0A5478(0x1EE, &rect, 0.0f);
            func_0A1500(func_09F3F0(&rect), func_09F420(&rect), string);
        }
    }
    set = D_002FA5BC;
    if (set != 0) {
        if (set->pictures[0].image != 0)
            func_0A3F68(set->pictures[0].image, D_001D233C, D_001D2340, D_001D2344, D_001D2348, D_001D2404);
        selected = -1;
        for (i = 0; i < D_002FA4C0.count; i++) {
            int slot = D_002FA4C0.items[i]->id - 1;
            void *image = set->pictures[D_001D23A8[slot].picture].image;

            if (image != 0) {
                if (slot == D_001D2368)
                    selected = slot;
                else
                    func_0A3F68(image, D_001D23A8[slot].x, D_001D23A8[slot].y, D_001D23A8[slot].size, D_001D23A8[slot].size, D_001D2404);
            }
        }
        if (selected != -1) {
            short x = Blend(D_001D23A8[selected].x, D_001D235C);
            unsigned int y = Blend(D_001D23A8[selected].y, D_001D2360);
            unsigned int size = Blend(D_001D23A8[selected].size, D_001D2364);

            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_09C590)(D_001D23A8[selected].x, D_001D23A8[selected].y, 0x30FFFFFF, x, y - size / 4, 0x00FFFFFF, x, y - size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_09C590)(D_001D23A8[selected].x, D_001D23A8[selected].y, 0x30FFFFFF, x, y - size / 8, 0xFFFFFFFF, x, y + size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_09C590)(D_001D23A8[selected].x, D_001D23A8[selected].y, 0x30FFFFFF, x, y + size / 4, 0x00FFFFFF, x, y + size / 8, 0xFFFFFFFF);
            func_097650(9);
            func_0A3F68(set->pictures[D_001D23A8[selected].picture].image, x, y, size, size, D_001D2404);
        }
    }
}
