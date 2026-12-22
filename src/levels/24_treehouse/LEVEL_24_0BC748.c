/* RAC5 role
 * Symbol: func_0BC748
 * Name: DrawLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: high
 * Behavior: Draws the level select menu unless the global disable byte is
 *   set. It draws the title and the button texts, the list D_002F4F40, and for
 *   the selected entry a text made of two counters, the name of the level and
 *   a message that depends on the kind of the entry found by func_01A450; a
 *   message of kind 2 is shown in a scrolling panel. When the picture set is
 *   loaded it draws the background picture and one small picture per listed
 *   level, and for the current level three shaded triangles from its slot to
 *   an enlarged picture whose position and size are interpolated by a counter.
 * Evidence: A neighbour function is the update of the same menu and uses the
 *   same list and counters. func_0A7F80 fills a rectangle from a table id,
 *   func_127FB0 returns a text, func_0A6A70 draws an image, and D_001CFBEC and
 *   D_001CFBF0 are the current value and the length of the interpolation. What
 *   the two numbers returned by func_025B88 and func_025B68 count is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0BC748; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0BC748 */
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

extern unsigned char D_001CFC80;
extern int D_001CFC84;
extern int D_001CFBF4;
extern void *D_001CFBFC;
extern unsigned short D_001CFBCC;
extern unsigned short D_001CFBD0;
extern unsigned short D_001CFBD4;
extern unsigned short D_001CFBD8;
extern unsigned short D_001CFBBC;
extern unsigned short D_001CFBC0;
extern unsigned short D_001CFBC4;
extern unsigned short D_001CFBC8;
extern int D_001CFBDC;
extern int D_001CFBE0;
extern int D_001CFBE4;
extern int D_001CFBE8;
extern int D_001CFBEC;
extern int D_001CFBF0;
extern Slot D_001CFC28[];
extern List D_002F4F40;
extern TextPanel D_002F4FE8;
extern PictureSet *D_002F503C;
extern char D_001E3A38[];
extern char D_001E3A40[];

extern Item *func_0B3C98(void *list);
extern void func_0B3CF0(void *list);
extern void func_0A8320(int id, unsigned int color, float depth);
extern int func_0A7F80(unsigned int id, Rect *rect, float depth);
extern char *func_127FB0(int id);
extern void func_0A33D0(short x, short y, char *text, float sx, float sy);
extern void func_0A4970(short x, short y, char *text, float sx, float sy);
extern int func_0A1EF8(Rect *rect);
extern int func_0A1F28(Rect *rect);
extern void func_0A4008(short x, short y, char *text);
extern void func_0A4718(short x, short y, char *text);
extern void func_0A2C78(void);
extern void func_0A2920(void);
extern int func_025B68(int index);
extern int func_025B88(unsigned int index);
extern void func_0A6DC8(int icon, Rect *rect, unsigned int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_0A6A70(void *image, short x, short y, unsigned short width, unsigned short height, int color);
extern char *func_127A48(int id, int a);
extern Entry *func_01A450(int group);
extern void func_0A4D78(TextPanel *panel);
extern void func_09F0C8(void);
extern void func_09A188(int a);

static inline int Blend(int from, int to)
{
    return from + (to - from) * D_001CFBEC / D_001CFBF0;
}

void func_0BC748(void)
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

    if (D_001CFC80)
        return;
    item = func_0B3C98(&D_002F4F40);
    func_0A8320(0x32, 0xFFFFFFFF, 0.0f);
    func_0A7F80(0x1F4, &rect, 0.0f);
    func_0A33D0(rect.x, rect.bottom, func_127FB0(0x223), 0.75f, 0.75f);
    func_0A7F80(0x1F3, &rect, 0.0f);
    func_0A4970(rect.right, rect.bottom, func_127FB0(0x1CA), 0.75f, 0.75f);
    func_0A7F80(0x1F0, &rect, 0.0f);
    func_0A4008(func_0A1EF8(&rect), rect.bottom, func_127FB0(0x24E));
    func_0A2C78();
    func_0A2920();
    func_0B3CF0(&D_002F4F40);
    if (item != 0) {
        total = func_025B68(item->id);
        if (total != 0) {
            done = func_025B88(item->id);
            func_0A7F80(0x1F2, &rect, 0.0f);
            func_0A6DC8(7, &rect, 0xFFFFFFFF);
            sprintf(text, D_001E3A38, done, total);
            func_0A7F80(0x1F1, &rect, 0.0f);
            func_0A4008(func_0A1EF8(&rect), func_0A1F28(&rect), text);
        }
    }
    if (D_001CFBF4 != 0)
        func_0A6A70(D_001CFBFC, D_001CFBCC, D_001CFBD0, D_001CFBD4, D_001CFBD8, D_001CFC84);
    if (item != 0) {
        func_0A7F80(0x1EB, &rect, 0.0f);
        scrolls = 0;
        func_0A4718(rect.right, rect.bottom, func_127A48(item->id, 0));
        entry = func_01A450(item->id);
        if (entry != 0) {
            switch (entry->kind) {
            case 1:
                string = D_001E3A40;
                break;
            case 2:
                scrolls = 1;
                string = func_127FB0(entry->text);
                break;
            case 3:
                string = func_127FB0(0x307);
                break;
            default:
                string = func_127FB0(0x308);
                break;
            }
        } else {
            string = func_127FB0(0x308);
        }
        if (scrolls) {
            D_002F4FE8.text = string;
            func_0A4D78(&D_002F4FE8);
        } else {
            func_0A7F80(0x1EE, &rect, 0.0f);
            func_0A4008(func_0A1EF8(&rect), func_0A1F28(&rect), string);
        }
    }
    set = D_002F503C;
    if (set != 0) {
        if (set->pictures[0].image != 0)
            func_0A6A70(set->pictures[0].image, D_001CFBBC, D_001CFBC0, D_001CFBC4, D_001CFBC8, D_001CFC84);
        selected = -1;
        for (i = 0; i < D_002F4F40.count; i++) {
            int slot = D_002F4F40.items[i]->id - 1;
            void *image = set->pictures[D_001CFC28[slot].picture].image;

            if (image != 0) {
                if (slot == D_001CFBE8)
                    selected = slot;
                else
                    func_0A6A70(image, D_001CFC28[slot].x, D_001CFC28[slot].y, D_001CFC28[slot].size, D_001CFC28[slot].size, D_001CFC84);
            }
        }
        if (selected != -1) {
            short x = Blend(D_001CFC28[selected].x, D_001CFBDC);
            unsigned int y = Blend(D_001CFC28[selected].y, D_001CFBE0);
            unsigned int size = Blend(D_001CFC28[selected].size, D_001CFBE4);

            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_09F0C8)(D_001CFC28[selected].x, D_001CFC28[selected].y, 0x30FFFFFF, x, y - size / 4, 0x00FFFFFF, x, y - size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_09F0C8)(D_001CFC28[selected].x, D_001CFC28[selected].y, 0x30FFFFFF, x, y - size / 8, 0xFFFFFFFF, x, y + size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_09F0C8)(D_001CFC28[selected].x, D_001CFC28[selected].y, 0x30FFFFFF, x, y + size / 4, 0x00FFFFFF, x, y + size / 8, 0xFFFFFFFF);
            func_09A188(9);
            func_0A6A70(set->pictures[D_001CFC28[selected].picture].image, x, y, size, size, D_001CFC84);
        }
    }
}
