/* RAC5 role
 * Symbol: func_0B1878
 * Name: DrawLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: high
 * Behavior: Draws the level select menu unless the global disable byte is
 *   set. It draws the title and the button texts, the list D_002682C0, and for
 *   the selected entry a text made of two counters, the name of the level and
 *   a message that depends on the kind of the entry found by func_019E50; a
 *   message of kind 2 is shown in a scrolling panel. When the picture set is
 *   loaded it draws the background picture and one small picture per listed
 *   level, and for the current level three shaded triangles from its slot to
 *   an enlarged picture whose position and size are interpolated by a counter.
 * Evidence: A neighbour function is the update of the same menu and uses the
 *   same list and counters. func_09C2F0 fills a rectangle from a table id,
 *   func_10E8A8 returns a text, func_09ADE0 draws an image, and D_001A05E4 and
 *   D_001A05E8 are the current value and the length of the interpolation. What
 *   the two numbers returned by func_0258A0 and func_025880 count is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0B1878; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0B1878 */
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

extern unsigned char D_001A0678;
extern int D_001A067C;
extern int D_001A05EC;
extern void *D_001A05F4;
extern unsigned short D_001A05C4;
extern unsigned short D_001A05C8;
extern unsigned short D_001A05CC;
extern unsigned short D_001A05D0;
extern unsigned short D_001A05B4;
extern unsigned short D_001A05B8;
extern unsigned short D_001A05BC;
extern unsigned short D_001A05C0;
extern int D_001A05D4;
extern int D_001A05D8;
extern int D_001A05DC;
extern int D_001A05E0;
extern int D_001A05E4;
extern int D_001A05E8;
extern Slot D_001A0620[];
extern List D_002682C0;
extern TextPanel D_00268368;
extern PictureSet *D_002683BC;
extern char D_001BAE78[];
extern char D_001BAE80[];

extern Item *func_0A8998(void *list);
extern void func_0A89F0(void *list);
extern void func_09C690(int id, unsigned int color, float depth);
extern int func_09C2F0(unsigned int id, Rect *rect, float depth);
extern char *func_10E8A8(int id);
extern void func_097740(short x, short y, char *text, float sx, float sy);
extern void func_098CE0(short x, short y, char *text, float sx, float sy);
extern int func_096208(Rect *rect);
extern int func_096238(Rect *rect);
extern void func_098378(short x, short y, char *text);
extern void func_098A88(short x, short y, char *text);
extern void func_096FE8(void);
extern void func_096C90(void);
extern int func_025880(int index);
extern int func_0258A0(unsigned int index);
extern void func_09B138(int icon, Rect *rect, unsigned int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_09ADE0(void *image, short x, short y, unsigned short width, unsigned short height, int color);
extern char *func_10E340(int id, int a);
extern Entry *func_019E50(int group);
extern void func_0990E8(TextPanel *panel);
extern void func_093EB8(void);
extern void func_08F0C0(int a);

static inline int Blend(int from, int to)
{
    return from + (to - from) * D_001A05E4 / D_001A05E8;
}

void func_0B1878(void)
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

    if (D_001A0678)
        return;
    item = func_0A8998(&D_002682C0);
    func_09C690(0x32, 0xFFFFFFFF, 0.0f);
    func_09C2F0(0x1F4, &rect, 0.0f);
    func_097740(rect.x, rect.bottom, func_10E8A8(0x223), 0.75f, 0.75f);
    func_09C2F0(0x1F3, &rect, 0.0f);
    func_098CE0(rect.right, rect.bottom, func_10E8A8(0x1CA), 0.75f, 0.75f);
    func_09C2F0(0x1F0, &rect, 0.0f);
    func_098378(func_096208(&rect), rect.bottom, func_10E8A8(0x24E));
    func_096FE8();
    func_096C90();
    func_0A89F0(&D_002682C0);
    if (item != 0) {
        total = func_025880(item->id);
        if (total != 0) {
            done = func_0258A0(item->id);
            func_09C2F0(0x1F2, &rect, 0.0f);
            func_09B138(7, &rect, 0xFFFFFFFF);
            sprintf(text, D_001BAE78, done, total);
            func_09C2F0(0x1F1, &rect, 0.0f);
            func_098378(func_096208(&rect), func_096238(&rect), text);
        }
    }
    if (D_001A05EC != 0)
        func_09ADE0(D_001A05F4, D_001A05C4, D_001A05C8, D_001A05CC, D_001A05D0, D_001A067C);
    if (item != 0) {
        func_09C2F0(0x1EB, &rect, 0.0f);
        scrolls = 0;
        func_098A88(rect.right, rect.bottom, func_10E340(item->id, 0));
        entry = func_019E50(item->id);
        if (entry != 0) {
            switch (entry->kind) {
            case 1:
                string = D_001BAE80;
                break;
            case 2:
                scrolls = 1;
                string = func_10E8A8(entry->text);
                break;
            case 3:
                string = func_10E8A8(0x307);
                break;
            default:
                string = func_10E8A8(0x308);
                break;
            }
        } else {
            string = func_10E8A8(0x308);
        }
        if (scrolls) {
            D_00268368.text = string;
            func_0990E8(&D_00268368);
        } else {
            func_09C2F0(0x1EE, &rect, 0.0f);
            func_098378(func_096208(&rect), func_096238(&rect), string);
        }
    }
    set = D_002683BC;
    if (set != 0) {
        if (set->pictures[0].image != 0)
            func_09ADE0(set->pictures[0].image, D_001A05B4, D_001A05B8, D_001A05BC, D_001A05C0, D_001A067C);
        selected = -1;
        for (i = 0; i < D_002682C0.count; i++) {
            int slot = D_002682C0.items[i]->id - 1;
            void *image = set->pictures[D_001A0620[slot].picture].image;

            if (image != 0) {
                if (slot == D_001A05E0)
                    selected = slot;
                else
                    func_09ADE0(image, D_001A0620[slot].x, D_001A0620[slot].y, D_001A0620[slot].size, D_001A0620[slot].size, D_001A067C);
            }
        }
        if (selected != -1) {
            short x = Blend(D_001A0620[selected].x, D_001A05D4);
            unsigned int y = Blend(D_001A0620[selected].y, D_001A05D8);
            unsigned int size = Blend(D_001A0620[selected].size, D_001A05DC);

            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_093EB8)(D_001A0620[selected].x, D_001A0620[selected].y, 0x30FFFFFF, x, y - size / 4, 0x00FFFFFF, x, y - size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_093EB8)(D_001A0620[selected].x, D_001A0620[selected].y, 0x30FFFFFF, x, y - size / 8, 0xFFFFFFFF, x, y + size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_093EB8)(D_001A0620[selected].x, D_001A0620[selected].y, 0x30FFFFFF, x, y + size / 4, 0x00FFFFFF, x, y + size / 8, 0xFFFFFFFF);
            func_08F0C0(9);
            func_09ADE0(set->pictures[D_001A0620[selected].picture].image, x, y, size, size, D_001A067C);
        }
    }
}
