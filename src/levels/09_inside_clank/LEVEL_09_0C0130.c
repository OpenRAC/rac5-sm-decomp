/* RAC5 role
 * Symbol: func_0C0130
 * Name: DrawLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: high
 * Behavior: Draws the level select menu unless the global disable byte is
 *   set. It draws the title and the button texts, the list D_00310800, and for
 *   the selected entry a text made of two counters, the name of the level and
 *   a message that depends on the kind of the entry found by func_01B250; a
 *   message of kind 2 is shown in a scrolling panel. When the picture set is
 *   loaded it draws the background picture and one small picture per listed
 *   level, and for the current level three shaded triangles from its slot to
 *   an enlarged picture whose position and size are interpolated by a counter.
 * Evidence: A neighbour function is the update of the same menu and uses the
 *   same list and counters. func_0AB9B8 fills a rectangle from a table id,
 *   func_12B448 returns a text, func_0AA4A8 draws an image, and D_001E8D6C and
 *   D_001E8D70 are the current value and the length of the interpolation. What
 *   the two numbers returned by func_027358 and func_027338 count is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0C0130; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0C0130 */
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

extern unsigned char D_001E8E00;
extern int D_001E8E04;
extern int D_001E8D74;
extern void *D_001E8D7C;
extern unsigned short D_001E8D4C;
extern unsigned short D_001E8D50;
extern unsigned short D_001E8D54;
extern unsigned short D_001E8D58;
extern unsigned short D_001E8D3C;
extern unsigned short D_001E8D40;
extern unsigned short D_001E8D44;
extern unsigned short D_001E8D48;
extern int D_001E8D5C;
extern int D_001E8D60;
extern int D_001E8D64;
extern int D_001E8D68;
extern int D_001E8D6C;
extern int D_001E8D70;
extern Slot D_001E8DA8[];
extern List D_00310800;
extern TextPanel D_003108A8;
extern PictureSet *D_003108FC;
extern char D_001FC8B8[];
extern char D_001FC8C0[];

extern Item *func_0B76B8(void *list);
extern void func_0B7710(void *list);
extern void func_0ABD58(int id, unsigned int color, float depth);
extern int func_0AB9B8(unsigned int id, Rect *rect, float depth);
extern char *func_12B448(int id);
extern void func_0A6E08(short x, short y, char *text, float sx, float sy);
extern void func_0A83A8(short x, short y, char *text, float sx, float sy);
extern int func_0A5930(Rect *rect);
extern int func_0A5960(Rect *rect);
extern void func_0A7A40(short x, short y, char *text);
extern void func_0A8150(short x, short y, char *text);
extern void func_0A66B0(void);
extern void func_0A6358(void);
extern int func_027338(int index);
extern int func_027358(unsigned int index);
extern void func_0AA800(int icon, Rect *rect, unsigned int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_0AA4A8(void *image, short x, short y, unsigned short width, unsigned short height, int color);
extern char *func_12AEE0(int id, int a);
extern Entry *func_01B250(int group);
extern void func_0A87B0(TextPanel *panel);
extern void func_0A2B00(void);
extern void func_09DBC0(int a);

static inline int Blend(int from, int to)
{
    return from + (to - from) * D_001E8D6C / D_001E8D70;
}

void func_0C0130(void)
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

    if (D_001E8E00)
        return;
    item = func_0B76B8(&D_00310800);
    func_0ABD58(0x32, 0xFFFFFFFF, 0.0f);
    func_0AB9B8(0x1F4, &rect, 0.0f);
    func_0A6E08(rect.x, rect.bottom, func_12B448(0x223), 0.75f, 0.75f);
    func_0AB9B8(0x1F3, &rect, 0.0f);
    func_0A83A8(rect.right, rect.bottom, func_12B448(0x1CA), 0.75f, 0.75f);
    func_0AB9B8(0x1F0, &rect, 0.0f);
    func_0A7A40(func_0A5930(&rect), rect.bottom, func_12B448(0x24E));
    func_0A66B0();
    func_0A6358();
    func_0B7710(&D_00310800);
    if (item != 0) {
        total = func_027338(item->id);
        if (total != 0) {
            done = func_027358(item->id);
            func_0AB9B8(0x1F2, &rect, 0.0f);
            func_0AA800(7, &rect, 0xFFFFFFFF);
            sprintf(text, D_001FC8B8, done, total);
            func_0AB9B8(0x1F1, &rect, 0.0f);
            func_0A7A40(func_0A5930(&rect), func_0A5960(&rect), text);
        }
    }
    if (D_001E8D74 != 0)
        func_0AA4A8(D_001E8D7C, D_001E8D4C, D_001E8D50, D_001E8D54, D_001E8D58, D_001E8E04);
    if (item != 0) {
        func_0AB9B8(0x1EB, &rect, 0.0f);
        scrolls = 0;
        func_0A8150(rect.right, rect.bottom, func_12AEE0(item->id, 0));
        entry = func_01B250(item->id);
        if (entry != 0) {
            switch (entry->kind) {
            case 1:
                string = D_001FC8C0;
                break;
            case 2:
                scrolls = 1;
                string = func_12B448(entry->text);
                break;
            case 3:
                string = func_12B448(0x307);
                break;
            default:
                string = func_12B448(0x308);
                break;
            }
        } else {
            string = func_12B448(0x308);
        }
        if (scrolls) {
            D_003108A8.text = string;
            func_0A87B0(&D_003108A8);
        } else {
            func_0AB9B8(0x1EE, &rect, 0.0f);
            func_0A7A40(func_0A5930(&rect), func_0A5960(&rect), string);
        }
    }
    set = D_003108FC;
    if (set != 0) {
        if (set->pictures[0].image != 0)
            func_0AA4A8(set->pictures[0].image, D_001E8D3C, D_001E8D40, D_001E8D44, D_001E8D48, D_001E8E04);
        selected = -1;
        for (i = 0; i < D_00310800.count; i++) {
            int slot = D_00310800.items[i]->id - 1;
            void *image = set->pictures[D_001E8DA8[slot].picture].image;

            if (image != 0) {
                if (slot == D_001E8D68)
                    selected = slot;
                else
                    func_0AA4A8(image, D_001E8DA8[slot].x, D_001E8DA8[slot].y, D_001E8DA8[slot].size, D_001E8DA8[slot].size, D_001E8E04);
            }
        }
        if (selected != -1) {
            short x = Blend(D_001E8DA8[selected].x, D_001E8D5C);
            unsigned int y = Blend(D_001E8DA8[selected].y, D_001E8D60);
            unsigned int size = Blend(D_001E8DA8[selected].size, D_001E8D64);

            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0A2B00)(D_001E8DA8[selected].x, D_001E8DA8[selected].y, 0x30FFFFFF, x, y - size / 4, 0x00FFFFFF, x, y - size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0A2B00)(D_001E8DA8[selected].x, D_001E8DA8[selected].y, 0x30FFFFFF, x, y - size / 8, 0xFFFFFFFF, x, y + size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0A2B00)(D_001E8DA8[selected].x, D_001E8DA8[selected].y, 0x30FFFFFF, x, y + size / 4, 0x00FFFFFF, x, y + size / 8, 0xFFFFFFFF);
            func_09DBC0(9);
            func_0AA4A8(set->pictures[D_001E8DA8[selected].picture].image, x, y, size, size, D_001E8E04);
        }
    }
}
