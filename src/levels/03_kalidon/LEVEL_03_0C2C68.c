/* RAC5 role
 * Symbol: func_0C2C68
 * Name: DrawLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: high
 * Behavior: Draws the level select menu unless the global disable byte is
 *   set. It draws the title and the button texts, the list D_00343F00, and for
 *   the selected entry a text made of two counters, the name of the level and
 *   a message that depends on the kind of the entry found by func_01BBC8; a
 *   message of kind 2 is shown in a scrolling panel. When the picture set is
 *   loaded it draws the background picture and one small picture per listed
 *   level, and for the current level three shaded triangles from its slot to
 *   an enlarged picture whose position and size are interpolated by a counter.
 * Evidence: A neighbour function is the update of the same menu and uses the
 *   same list and counters. func_0AE488 fills a rectangle from a table id,
 *   func_130878 returns a text, func_0ACF78 draws an image, and D_002175EC and
 *   D_002175F0 are the current value and the length of the interpolation. What
 *   the two numbers returned by func_028230 and func_028210 count is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0C2C68; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0C2C68 */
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

extern unsigned char D_00217680;
extern int D_00217684;
extern int D_002175F4;
extern void *D_002175FC;
extern unsigned short D_002175CC;
extern unsigned short D_002175D0;
extern unsigned short D_002175D4;
extern unsigned short D_002175D8;
extern unsigned short D_002175BC;
extern unsigned short D_002175C0;
extern unsigned short D_002175C4;
extern unsigned short D_002175C8;
extern int D_002175DC;
extern int D_002175E0;
extern int D_002175E4;
extern int D_002175E8;
extern int D_002175EC;
extern int D_002175F0;
extern Slot D_00217628[];
extern List D_00343F00;
extern TextPanel D_00343FA8;
extern PictureSet *D_00343FFC;
extern char D_0022BBB8[];
extern char D_0022BBC0[];

extern Item *func_0BA1F0(void *list);
extern void func_0BA248(void *list);
extern void func_0AE828(int id, unsigned int color, float depth);
extern int func_0AE488(unsigned int id, Rect *rect, float depth);
extern char *func_130878(int id);
extern void func_0A98D8(short x, short y, char *text, float sx, float sy);
extern void func_0AAE78(short x, short y, char *text, float sx, float sy);
extern int func_0A8400(Rect *rect);
extern int func_0A8430(Rect *rect);
extern void func_0AA510(short x, short y, char *text);
extern void func_0AAC20(short x, short y, char *text);
extern void func_0A9180(void);
extern void func_0A8E28(void);
extern int func_028210(int index);
extern int func_028230(unsigned int index);
extern void func_0AD2D0(int icon, Rect *rect, unsigned int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_0ACF78(void *image, short x, short y, unsigned short width, unsigned short height, int color);
extern char *func_130310(int id, int a);
extern Entry *func_01BBC8(int group);
extern void func_0AB280(TextPanel *panel);
extern void func_0A55D0(void);
extern void func_0A0690(int a);

static inline int Blend(int from, int to)
{
    return from + (to - from) * D_002175EC / D_002175F0;
}

void func_0C2C68(void)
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

    if (D_00217680)
        return;
    item = func_0BA1F0(&D_00343F00);
    func_0AE828(0x32, 0xFFFFFFFF, 0.0f);
    func_0AE488(0x1F4, &rect, 0.0f);
    func_0A98D8(rect.x, rect.bottom, func_130878(0x223), 0.75f, 0.75f);
    func_0AE488(0x1F3, &rect, 0.0f);
    func_0AAE78(rect.right, rect.bottom, func_130878(0x1CA), 0.75f, 0.75f);
    func_0AE488(0x1F0, &rect, 0.0f);
    func_0AA510(func_0A8400(&rect), rect.bottom, func_130878(0x24E));
    func_0A9180();
    func_0A8E28();
    func_0BA248(&D_00343F00);
    if (item != 0) {
        total = func_028210(item->id);
        if (total != 0) {
            done = func_028230(item->id);
            func_0AE488(0x1F2, &rect, 0.0f);
            func_0AD2D0(7, &rect, 0xFFFFFFFF);
            sprintf(text, D_0022BBB8, done, total);
            func_0AE488(0x1F1, &rect, 0.0f);
            func_0AA510(func_0A8400(&rect), func_0A8430(&rect), text);
        }
    }
    if (D_002175F4 != 0)
        func_0ACF78(D_002175FC, D_002175CC, D_002175D0, D_002175D4, D_002175D8, D_00217684);
    if (item != 0) {
        func_0AE488(0x1EB, &rect, 0.0f);
        scrolls = 0;
        func_0AAC20(rect.right, rect.bottom, func_130310(item->id, 0));
        entry = func_01BBC8(item->id);
        if (entry != 0) {
            switch (entry->kind) {
            case 1:
                string = D_0022BBC0;
                break;
            case 2:
                scrolls = 1;
                string = func_130878(entry->text);
                break;
            case 3:
                string = func_130878(0x307);
                break;
            default:
                string = func_130878(0x308);
                break;
            }
        } else {
            string = func_130878(0x308);
        }
        if (scrolls) {
            D_00343FA8.text = string;
            func_0AB280(&D_00343FA8);
        } else {
            func_0AE488(0x1EE, &rect, 0.0f);
            func_0AA510(func_0A8400(&rect), func_0A8430(&rect), string);
        }
    }
    set = D_00343FFC;
    if (set != 0) {
        if (set->pictures[0].image != 0)
            func_0ACF78(set->pictures[0].image, D_002175BC, D_002175C0, D_002175C4, D_002175C8, D_00217684);
        selected = -1;
        for (i = 0; i < D_00343F00.count; i++) {
            int slot = D_00343F00.items[i]->id - 1;
            void *image = set->pictures[D_00217628[slot].picture].image;

            if (image != 0) {
                if (slot == D_002175E8)
                    selected = slot;
                else
                    func_0ACF78(image, D_00217628[slot].x, D_00217628[slot].y, D_00217628[slot].size, D_00217628[slot].size, D_00217684);
            }
        }
        if (selected != -1) {
            short x = Blend(D_00217628[selected].x, D_002175DC);
            unsigned int y = Blend(D_00217628[selected].y, D_002175E0);
            unsigned int size = Blend(D_00217628[selected].size, D_002175E4);

            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0A55D0)(D_00217628[selected].x, D_00217628[selected].y, 0x30FFFFFF, x, y - size / 4, 0x00FFFFFF, x, y - size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0A55D0)(D_00217628[selected].x, D_00217628[selected].y, 0x30FFFFFF, x, y - size / 8, 0xFFFFFFFF, x, y + size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0A55D0)(D_00217628[selected].x, D_00217628[selected].y, 0x30FFFFFF, x, y + size / 4, 0x00FFFFFF, x, y + size / 8, 0xFFFFFFFF);
            func_0A0690(9);
            func_0ACF78(set->pictures[D_00217628[selected].picture].image, x, y, size, size, D_00217684);
        }
    }
}
