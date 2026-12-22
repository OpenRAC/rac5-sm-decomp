/* RAC5 role
 * Symbol: func_0B1330
 * Name: DrawLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: high
 * Behavior: Draws the level select menu unless the global disable byte is
 *   set. It draws the title and the button texts, the list D_0027EC40, and for
 *   the selected entry a text made of two counters, the name of the level and
 *   a message that depends on the kind of the entry found by func_018478; a
 *   message of kind 2 is shown in a scrolling panel. When the picture set is
 *   loaded it draws the background picture and one small picture per listed
 *   level, and for the current level three shaded triangles from its slot to
 *   an enlarged picture whose position and size are interpolated by a counter.
 * Evidence: A neighbour function is the update of the same menu and uses the
 *   same list and counters. func_09CD18 fills a rectangle from a table id,
 *   func_109980 returns a text, func_09B808 draws an image, and D_0015E2EC and
 *   D_0015E2F0 are the current value and the length of the interpolation. What
 *   the two numbers returned by func_022BE8 and func_022BC8 count is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0B1330; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0B1330 */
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

extern unsigned char D_0015E380;
extern int D_0015E384;
extern int D_0015E2F4;
extern void *D_0015E2FC;
extern unsigned short D_0015E2CC;
extern unsigned short D_0015E2D0;
extern unsigned short D_0015E2D4;
extern unsigned short D_0015E2D8;
extern unsigned short D_0015E2BC;
extern unsigned short D_0015E2C0;
extern unsigned short D_0015E2C4;
extern unsigned short D_0015E2C8;
extern int D_0015E2DC;
extern int D_0015E2E0;
extern int D_0015E2E4;
extern int D_0015E2E8;
extern int D_0015E2EC;
extern int D_0015E2F0;
extern Slot D_0015E328[];
extern List D_0027EC40;
extern TextPanel D_0027ECE8;
extern PictureSet *D_0027ED3C;
extern char D_00170138[];
extern char D_00170140[];

extern Item *func_0A88B0(void *list);
extern void func_0A8908(void *list);
extern void func_09D0B8(int id, unsigned int color, float depth);
extern int func_09CD18(unsigned int id, Rect *rect, float depth);
extern char *func_109980(int id);
extern void func_098168(short x, short y, char *text, float sx, float sy);
extern void func_099708(short x, short y, char *text, float sx, float sy);
extern int func_096C90(Rect *rect);
extern int func_096CC0(Rect *rect);
extern void func_098DA0(short x, short y, char *text);
extern void func_0994B0(short x, short y, char *text);
extern void func_097A10(void);
extern void func_0976B8(void);
extern int func_022BC8(int index);
extern int func_022BE8(unsigned int index);
extern void func_09BB60(int icon, Rect *rect, unsigned int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_09B808(void *image, short x, short y, unsigned short width, unsigned short height, int color);
extern char *func_109418(int id, int a);
extern Entry *func_018478(int group);
extern void func_099B10(TextPanel *panel);
extern void func_093E60(void);
extern void func_08EF88(int a);

static inline int Blend(int from, int to)
{
    return from + (to - from) * D_0015E2EC / D_0015E2F0;
}

void func_0B1330(void)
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

    if (D_0015E380)
        return;
    item = func_0A88B0(&D_0027EC40);
    func_09D0B8(0x32, 0xFFFFFFFF, 0.0f);
    func_09CD18(0x1F4, &rect, 0.0f);
    func_098168(rect.x, rect.bottom, func_109980(0x223), 0.75f, 0.75f);
    func_09CD18(0x1F3, &rect, 0.0f);
    func_099708(rect.right, rect.bottom, func_109980(0x1CA), 0.75f, 0.75f);
    func_09CD18(0x1F0, &rect, 0.0f);
    func_098DA0(func_096C90(&rect), rect.bottom, func_109980(0x24E));
    func_097A10();
    func_0976B8();
    func_0A8908(&D_0027EC40);
    if (item != 0) {
        total = func_022BC8(item->id);
        if (total != 0) {
            done = func_022BE8(item->id);
            func_09CD18(0x1F2, &rect, 0.0f);
            func_09BB60(7, &rect, 0xFFFFFFFF);
            sprintf(text, D_00170138, done, total);
            func_09CD18(0x1F1, &rect, 0.0f);
            func_098DA0(func_096C90(&rect), func_096CC0(&rect), text);
        }
    }
    if (D_0015E2F4 != 0)
        func_09B808(D_0015E2FC, D_0015E2CC, D_0015E2D0, D_0015E2D4, D_0015E2D8, D_0015E384);
    if (item != 0) {
        func_09CD18(0x1EB, &rect, 0.0f);
        scrolls = 0;
        func_0994B0(rect.right, rect.bottom, func_109418(item->id, 0));
        entry = func_018478(item->id);
        if (entry != 0) {
            switch (entry->kind) {
            case 1:
                string = D_00170140;
                break;
            case 2:
                scrolls = 1;
                string = func_109980(entry->text);
                break;
            case 3:
                string = func_109980(0x307);
                break;
            default:
                string = func_109980(0x308);
                break;
            }
        } else {
            string = func_109980(0x308);
        }
        if (scrolls) {
            D_0027ECE8.text = string;
            func_099B10(&D_0027ECE8);
        } else {
            func_09CD18(0x1EE, &rect, 0.0f);
            func_098DA0(func_096C90(&rect), func_096CC0(&rect), string);
        }
    }
    set = D_0027ED3C;
    if (set != 0) {
        if (set->pictures[0].image != 0)
            func_09B808(set->pictures[0].image, D_0015E2BC, D_0015E2C0, D_0015E2C4, D_0015E2C8, D_0015E384);
        selected = -1;
        for (i = 0; i < D_0027EC40.count; i++) {
            int slot = D_0027EC40.items[i]->id - 1;
            void *image = set->pictures[D_0015E328[slot].picture].image;

            if (image != 0) {
                if (slot == D_0015E2E8)
                    selected = slot;
                else
                    func_09B808(image, D_0015E328[slot].x, D_0015E328[slot].y, D_0015E328[slot].size, D_0015E328[slot].size, D_0015E384);
            }
        }
        if (selected != -1) {
            short x = Blend(D_0015E328[selected].x, D_0015E2DC);
            unsigned int y = Blend(D_0015E328[selected].y, D_0015E2E0);
            unsigned int size = Blend(D_0015E328[selected].size, D_0015E2E4);

            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_093E60)(D_0015E328[selected].x, D_0015E328[selected].y, 0x30FFFFFF, x, y - size / 4, 0x00FFFFFF, x, y - size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_093E60)(D_0015E328[selected].x, D_0015E328[selected].y, 0x30FFFFFF, x, y - size / 8, 0xFFFFFFFF, x, y + size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_093E60)(D_0015E328[selected].x, D_0015E328[selected].y, 0x30FFFFFF, x, y + size / 4, 0x00FFFFFF, x, y + size / 8, 0xFFFFFFFF);
            func_08EF88(9);
            func_09B808(set->pictures[D_0015E328[selected].picture].image, x, y, size, size, D_0015E384);
        }
    }
}
