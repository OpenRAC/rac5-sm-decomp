/* RAC5 role
 * Symbol: func_0C4EE0
 * Name: DrawLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: high
 * Behavior: Draws the level select menu unless the global disable byte is
 *   set. It draws the title and the button texts, the list D_0033E980, and for
 *   the selected entry a text made of two counters, the name of the level and
 *   a message that depends on the kind of the entry found by func_01C520; a
 *   message of kind 2 is shown in a scrolling panel. When the picture set is
 *   loaded it draws the background picture and one small picture per listed
 *   level, and for the current level three shaded triangles from its slot to
 *   an enlarged picture whose position and size are interpolated by a counter.
 * Evidence: A neighbour function is the update of the same menu and uses the
 *   same list and counters. func_0B0708 fills a rectangle from a table id,
 *   func_1354B0 returns a text, func_0AF1F8 draws an image, and D_0021326C and
 *   D_00213270 are the current value and the length of the interpolation. What
 *   the two numbers returned by func_0286B0 and func_028690 count is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0C4EE0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0C4EE0 */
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

extern unsigned char D_00213300;
extern int D_00213304;
extern int D_00213274;
extern void *D_0021327C;
extern unsigned short D_0021324C;
extern unsigned short D_00213250;
extern unsigned short D_00213254;
extern unsigned short D_00213258;
extern unsigned short D_0021323C;
extern unsigned short D_00213240;
extern unsigned short D_00213244;
extern unsigned short D_00213248;
extern int D_0021325C;
extern int D_00213260;
extern int D_00213264;
extern int D_00213268;
extern int D_0021326C;
extern int D_00213270;
extern Slot D_002132A8[];
extern List D_0033E980;
extern TextPanel D_0033EA28;
extern PictureSet *D_0033EA7C;
extern char D_002279B8[];
extern char D_002279C0[];

extern Item *func_0BC468(void *list);
extern void func_0BC4C0(void *list);
extern void func_0B0AA8(int id, unsigned int color, float depth);
extern int func_0B0708(unsigned int id, Rect *rect, float depth);
extern char *func_1354B0(int id);
extern void func_0ABB58(short x, short y, char *text, float sx, float sy);
extern void func_0AD0F8(short x, short y, char *text, float sx, float sy);
extern int func_0AA680(Rect *rect);
extern int func_0AA6B0(Rect *rect);
extern void func_0AC790(short x, short y, char *text);
extern void func_0ACEA0(short x, short y, char *text);
extern void func_0AB400(void);
extern void func_0AB0A8(void);
extern int func_028690(int index);
extern int func_0286B0(unsigned int index);
extern void func_0AF550(int icon, Rect *rect, unsigned int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_0AF1F8(void *image, short x, short y, unsigned short width, unsigned short height, int color);
extern char *func_134F48(int id, int a);
extern Entry *func_01C520(int group);
extern void func_0AD500(TextPanel *panel);
extern void func_0A7850(void);
extern void func_0A2910(int a);

static inline int Blend(int from, int to)
{
    return from + (to - from) * D_0021326C / D_00213270;
}

void func_0C4EE0(void)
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

    if (D_00213300)
        return;
    item = func_0BC468(&D_0033E980);
    func_0B0AA8(0x32, 0xFFFFFFFF, 0.0f);
    func_0B0708(0x1F4, &rect, 0.0f);
    func_0ABB58(rect.x, rect.bottom, func_1354B0(0x223), 0.75f, 0.75f);
    func_0B0708(0x1F3, &rect, 0.0f);
    func_0AD0F8(rect.right, rect.bottom, func_1354B0(0x1CA), 0.75f, 0.75f);
    func_0B0708(0x1F0, &rect, 0.0f);
    func_0AC790(func_0AA680(&rect), rect.bottom, func_1354B0(0x24E));
    func_0AB400();
    func_0AB0A8();
    func_0BC4C0(&D_0033E980);
    if (item != 0) {
        total = func_028690(item->id);
        if (total != 0) {
            done = func_0286B0(item->id);
            func_0B0708(0x1F2, &rect, 0.0f);
            func_0AF550(7, &rect, 0xFFFFFFFF);
            sprintf(text, D_002279B8, done, total);
            func_0B0708(0x1F1, &rect, 0.0f);
            func_0AC790(func_0AA680(&rect), func_0AA6B0(&rect), text);
        }
    }
    if (D_00213274 != 0)
        func_0AF1F8(D_0021327C, D_0021324C, D_00213250, D_00213254, D_00213258, D_00213304);
    if (item != 0) {
        func_0B0708(0x1EB, &rect, 0.0f);
        scrolls = 0;
        func_0ACEA0(rect.right, rect.bottom, func_134F48(item->id, 0));
        entry = func_01C520(item->id);
        if (entry != 0) {
            switch (entry->kind) {
            case 1:
                string = D_002279C0;
                break;
            case 2:
                scrolls = 1;
                string = func_1354B0(entry->text);
                break;
            case 3:
                string = func_1354B0(0x307);
                break;
            default:
                string = func_1354B0(0x308);
                break;
            }
        } else {
            string = func_1354B0(0x308);
        }
        if (scrolls) {
            D_0033EA28.text = string;
            func_0AD500(&D_0033EA28);
        } else {
            func_0B0708(0x1EE, &rect, 0.0f);
            func_0AC790(func_0AA680(&rect), func_0AA6B0(&rect), string);
        }
    }
    set = D_0033EA7C;
    if (set != 0) {
        if (set->pictures[0].image != 0)
            func_0AF1F8(set->pictures[0].image, D_0021323C, D_00213240, D_00213244, D_00213248, D_00213304);
        selected = -1;
        for (i = 0; i < D_0033E980.count; i++) {
            int slot = D_0033E980.items[i]->id - 1;
            void *image = set->pictures[D_002132A8[slot].picture].image;

            if (image != 0) {
                if (slot == D_00213268)
                    selected = slot;
                else
                    func_0AF1F8(image, D_002132A8[slot].x, D_002132A8[slot].y, D_002132A8[slot].size, D_002132A8[slot].size, D_00213304);
            }
        }
        if (selected != -1) {
            short x = Blend(D_002132A8[selected].x, D_0021325C);
            unsigned int y = Blend(D_002132A8[selected].y, D_00213260);
            unsigned int size = Blend(D_002132A8[selected].size, D_00213264);

            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0A7850)(D_002132A8[selected].x, D_002132A8[selected].y, 0x30FFFFFF, x, y - size / 4, 0x00FFFFFF, x, y - size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0A7850)(D_002132A8[selected].x, D_002132A8[selected].y, 0x30FFFFFF, x, y - size / 8, 0xFFFFFFFF, x, y + size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0A7850)(D_002132A8[selected].x, D_002132A8[selected].y, 0x30FFFFFF, x, y + size / 4, 0x00FFFFFF, x, y + size / 8, 0xFFFFFFFF);
            func_0A2910(9);
            func_0AF1F8(set->pictures[D_002132A8[selected].picture].image, x, y, size, size, D_00213304);
        }
    }
}
