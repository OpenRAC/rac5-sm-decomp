/* RAC5 role
 * Symbol: func_0A34C8
 * Name: DrawLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: high
 * Behavior: Draws the level select menu unless the global disable byte is
 *   set. It draws the title and the button texts, the list D_002408C0, and for
 *   the selected entry a text made of two counters, the name of the level and
 *   a message that depends on the kind of the entry found by func_018048; a
 *   message of kind 2 is shown in a scrolling panel. When the picture set is
 *   loaded it draws the background picture and one small picture per listed
 *   level, and for the current level three shaded triangles from its slot to
 *   an enlarged picture whose position and size are interpolated by a counter.
 * Evidence: A neighbour function is the update of the same menu and uses the
 *   same list and counters. func_08EFD0 fills a rectangle from a table id,
 *   func_0F1378 returns a text, func_08DAC0 draws an image, and D_00153BEC and
 *   D_00153BF0 are the current value and the length of the interpolation. What
 *   the two numbers returned by func_022208 and func_0221E8 count is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0A34C8, LEVEL_21.REL + 0x0A34C8; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0A34C8 */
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

extern unsigned char D_00153C80;
extern int D_00153C84;
extern int D_00153BF4;
extern void *D_00153BFC;
extern unsigned short D_00153BCC;
extern unsigned short D_00153BD0;
extern unsigned short D_00153BD4;
extern unsigned short D_00153BD8;
extern unsigned short D_00153BBC;
extern unsigned short D_00153BC0;
extern unsigned short D_00153BC4;
extern unsigned short D_00153BC8;
extern int D_00153BDC;
extern int D_00153BE0;
extern int D_00153BE4;
extern int D_00153BE8;
extern int D_00153BEC;
extern int D_00153BF0;
extern Slot D_00153C28[];
extern List D_002408C0;
extern TextPanel D_00240968;
extern PictureSet *D_002409BC;
extern char D_00167438[];
extern char D_00167440[];

extern Item *func_09AA50(void *list);
extern void func_09AAA8(void *list);
extern void func_08F370(int id, unsigned int color, float depth);
extern int func_08EFD0(unsigned int id, Rect *rect, float depth);
extern char *func_0F1378(int id);
extern void func_08A420(short x, short y, char *text, float sx, float sy);
extern void func_08B9C0(short x, short y, char *text, float sx, float sy);
extern int func_088F48(Rect *rect);
extern int func_088F78(Rect *rect);
extern void func_08B058(short x, short y, char *text);
extern void func_08B768(short x, short y, char *text);
extern void func_089CC8(void);
extern void func_089970(void);
extern int func_0221E8(int index);
extern int func_022208(unsigned int index);
extern void func_08DE18(int icon, Rect *rect, unsigned int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_08DAC0(void *image, short x, short y, unsigned short width, unsigned short height, int color);
extern char *func_0F0E10(int id, int a);
extern Entry *func_018048(int group);
extern void func_08BDC8(TextPanel *panel);
extern void func_086148(void);
extern void func_081270(int a);

static inline int Blend(int from, int to)
{
    return from + (to - from) * D_00153BEC / D_00153BF0;
}

void func_0A34C8(void)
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

    if (D_00153C80)
        return;
    item = func_09AA50(&D_002408C0);
    func_08F370(0x32, 0xFFFFFFFF, 0.0f);
    func_08EFD0(0x1F4, &rect, 0.0f);
    func_08A420(rect.x, rect.bottom, func_0F1378(0x223), 0.75f, 0.75f);
    func_08EFD0(0x1F3, &rect, 0.0f);
    func_08B9C0(rect.right, rect.bottom, func_0F1378(0x1CA), 0.75f, 0.75f);
    func_08EFD0(0x1F0, &rect, 0.0f);
    func_08B058(func_088F48(&rect), rect.bottom, func_0F1378(0x24E));
    func_089CC8();
    func_089970();
    func_09AAA8(&D_002408C0);
    if (item != 0) {
        total = func_0221E8(item->id);
        if (total != 0) {
            done = func_022208(item->id);
            func_08EFD0(0x1F2, &rect, 0.0f);
            func_08DE18(7, &rect, 0xFFFFFFFF);
            sprintf(text, D_00167438, done, total);
            func_08EFD0(0x1F1, &rect, 0.0f);
            func_08B058(func_088F48(&rect), func_088F78(&rect), text);
        }
    }
    if (D_00153BF4 != 0)
        func_08DAC0(D_00153BFC, D_00153BCC, D_00153BD0, D_00153BD4, D_00153BD8, D_00153C84);
    if (item != 0) {
        func_08EFD0(0x1EB, &rect, 0.0f);
        scrolls = 0;
        func_08B768(rect.right, rect.bottom, func_0F0E10(item->id, 0));
        entry = func_018048(item->id);
        if (entry != 0) {
            switch (entry->kind) {
            case 1:
                string = D_00167440;
                break;
            case 2:
                scrolls = 1;
                string = func_0F1378(entry->text);
                break;
            case 3:
                string = func_0F1378(0x307);
                break;
            default:
                string = func_0F1378(0x308);
                break;
            }
        } else {
            string = func_0F1378(0x308);
        }
        if (scrolls) {
            D_00240968.text = string;
            func_08BDC8(&D_00240968);
        } else {
            func_08EFD0(0x1EE, &rect, 0.0f);
            func_08B058(func_088F48(&rect), func_088F78(&rect), string);
        }
    }
    set = D_002409BC;
    if (set != 0) {
        if (set->pictures[0].image != 0)
            func_08DAC0(set->pictures[0].image, D_00153BBC, D_00153BC0, D_00153BC4, D_00153BC8, D_00153C84);
        selected = -1;
        for (i = 0; i < D_002408C0.count; i++) {
            int slot = D_002408C0.items[i]->id - 1;
            void *image = set->pictures[D_00153C28[slot].picture].image;

            if (image != 0) {
                if (slot == D_00153BE8)
                    selected = slot;
                else
                    func_08DAC0(image, D_00153C28[slot].x, D_00153C28[slot].y, D_00153C28[slot].size, D_00153C28[slot].size, D_00153C84);
            }
        }
        if (selected != -1) {
            short x = Blend(D_00153C28[selected].x, D_00153BDC);
            unsigned int y = Blend(D_00153C28[selected].y, D_00153BE0);
            unsigned int size = Blend(D_00153C28[selected].size, D_00153BE4);

            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_086148)(D_00153C28[selected].x, D_00153C28[selected].y, 0x30FFFFFF, x, y - size / 4, 0x00FFFFFF, x, y - size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_086148)(D_00153C28[selected].x, D_00153C28[selected].y, 0x30FFFFFF, x, y - size / 8, 0xFFFFFFFF, x, y + size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_086148)(D_00153C28[selected].x, D_00153C28[selected].y, 0x30FFFFFF, x, y + size / 4, 0x00FFFFFF, x, y + size / 8, 0xFFFFFFFF);
            func_081270(9);
            func_08DAC0(set->pictures[D_00153C28[selected].picture].image, x, y, size, size, D_00153C84);
        }
    }
}
