/* RAC5 role
 * Symbol: func_0C8698
 * Name: DrawLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: high
 * Behavior: Draws the level select menu unless the global disable byte is
 *   set. It draws the title and the button texts, the list D_00343880, and for
 *   the selected entry a text made of two counters, the name of the level and
 *   a message that depends on the kind of the entry found by func_01BAE0; a
 *   message of kind 2 is shown in a scrolling panel. When the picture set is
 *   loaded it draws the background picture and one small picture per listed
 *   level, and for the current level three shaded triangles from its slot to
 *   an enlarged picture whose position and size are interpolated by a counter.
 * Evidence: A neighbour function is the update of the same menu and uses the
 *   same list and counters. func_0B3958 fills a rectangle from a table id,
 *   func_13E930 returns a text, func_0B2448 draws an image, and D_0021842C and
 *   D_00218430 are the current value and the length of the interpolation. What
 *   the two numbers returned by func_027FB8 and func_027F98 count is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0C8698; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0C8698 */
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

extern unsigned char D_002184C0;
extern int D_002184C4;
extern int D_00218434;
extern void *D_0021843C;
extern unsigned short D_0021840C;
extern unsigned short D_00218410;
extern unsigned short D_00218414;
extern unsigned short D_00218418;
extern unsigned short D_002183FC;
extern unsigned short D_00218400;
extern unsigned short D_00218404;
extern unsigned short D_00218408;
extern int D_0021841C;
extern int D_00218420;
extern int D_00218424;
extern int D_00218428;
extern int D_0021842C;
extern int D_00218430;
extern Slot D_00218468[];
extern List D_00343880;
extern TextPanel D_00343928;
extern PictureSet *D_0034397C;
extern char D_0022C638[];
extern char D_0022C640[];

extern Item *func_0BFBE8(void *list);
extern void func_0BFC40(void *list);
extern void func_0B3CF8(int id, unsigned int color, float depth);
extern int func_0B3958(unsigned int id, Rect *rect, float depth);
extern char *func_13E930(int id);
extern void func_0AEDA8(short x, short y, char *text, float sx, float sy);
extern void func_0B0348(short x, short y, char *text, float sx, float sy);
extern int func_0AD890(Rect *rect);
extern int func_0AD8C0(Rect *rect);
extern void func_0AF9E0(short x, short y, char *text);
extern void func_0B00F0(short x, short y, char *text);
extern void func_0AE650(void);
extern void func_0AE2F8(void);
extern int func_027F98(int index);
extern int func_027FB8(unsigned int index);
extern void func_0B27A0(int icon, Rect *rect, unsigned int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_0B2448(void *image, short x, short y, unsigned short width, unsigned short height, int color);
extern char *func_13E3C8(int id, int a);
extern Entry *func_01BAE0(int group);
extern void func_0B0750(TextPanel *panel);
extern void func_0AAA60(void);
extern void func_0A5B20(int a);

static inline int Blend(int from, int to)
{
    return from + (to - from) * D_0021842C / D_00218430;
}

void func_0C8698(void)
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

    if (D_002184C0)
        return;
    item = func_0BFBE8(&D_00343880);
    func_0B3CF8(0x32, 0xFFFFFFFF, 0.0f);
    func_0B3958(0x1F4, &rect, 0.0f);
    func_0AEDA8(rect.x, rect.bottom, func_13E930(0x223), 0.75f, 0.75f);
    func_0B3958(0x1F3, &rect, 0.0f);
    func_0B0348(rect.right, rect.bottom, func_13E930(0x1CA), 0.75f, 0.75f);
    func_0B3958(0x1F0, &rect, 0.0f);
    func_0AF9E0(func_0AD890(&rect), rect.bottom, func_13E930(0x24E));
    func_0AE650();
    func_0AE2F8();
    func_0BFC40(&D_00343880);
    if (item != 0) {
        total = func_027F98(item->id);
        if (total != 0) {
            done = func_027FB8(item->id);
            func_0B3958(0x1F2, &rect, 0.0f);
            func_0B27A0(7, &rect, 0xFFFFFFFF);
            sprintf(text, D_0022C638, done, total);
            func_0B3958(0x1F1, &rect, 0.0f);
            func_0AF9E0(func_0AD890(&rect), func_0AD8C0(&rect), text);
        }
    }
    if (D_00218434 != 0)
        func_0B2448(D_0021843C, D_0021840C, D_00218410, D_00218414, D_00218418, D_002184C4);
    if (item != 0) {
        func_0B3958(0x1EB, &rect, 0.0f);
        scrolls = 0;
        func_0B00F0(rect.right, rect.bottom, func_13E3C8(item->id, 0));
        entry = func_01BAE0(item->id);
        if (entry != 0) {
            switch (entry->kind) {
            case 1:
                string = D_0022C640;
                break;
            case 2:
                scrolls = 1;
                string = func_13E930(entry->text);
                break;
            case 3:
                string = func_13E930(0x307);
                break;
            default:
                string = func_13E930(0x308);
                break;
            }
        } else {
            string = func_13E930(0x308);
        }
        if (scrolls) {
            D_00343928.text = string;
            func_0B0750(&D_00343928);
        } else {
            func_0B3958(0x1EE, &rect, 0.0f);
            func_0AF9E0(func_0AD890(&rect), func_0AD8C0(&rect), string);
        }
    }
    set = D_0034397C;
    if (set != 0) {
        if (set->pictures[0].image != 0)
            func_0B2448(set->pictures[0].image, D_002183FC, D_00218400, D_00218404, D_00218408, D_002184C4);
        selected = -1;
        for (i = 0; i < D_00343880.count; i++) {
            int slot = D_00343880.items[i]->id - 1;
            void *image = set->pictures[D_00218468[slot].picture].image;

            if (image != 0) {
                if (slot == D_00218428)
                    selected = slot;
                else
                    func_0B2448(image, D_00218468[slot].x, D_00218468[slot].y, D_00218468[slot].size, D_00218468[slot].size, D_002184C4);
            }
        }
        if (selected != -1) {
            short x = Blend(D_00218468[selected].x, D_0021841C);
            unsigned int y = Blend(D_00218468[selected].y, D_00218420);
            unsigned int size = Blend(D_00218468[selected].size, D_00218424);

            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0AAA60)(D_00218468[selected].x, D_00218468[selected].y, 0x30FFFFFF, x, y - size / 4, 0x00FFFFFF, x, y - size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0AAA60)(D_00218468[selected].x, D_00218468[selected].y, 0x30FFFFFF, x, y - size / 8, 0xFFFFFFFF, x, y + size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0AAA60)(D_00218468[selected].x, D_00218468[selected].y, 0x30FFFFFF, x, y + size / 4, 0x00FFFFFF, x, y + size / 8, 0xFFFFFFFF);
            func_0A5B20(9);
            func_0B2448(set->pictures[D_00218468[selected].picture].image, x, y, size, size, D_002184C4);
        }
    }
}
