/* RAC5 role
 * Symbol: func_0C1428
 * Name: DrawLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: high
 * Behavior: Draws the level select menu unless the global disable byte is
 *   set. It draws the title and the button texts, the list D_00314F40, and for
 *   the selected entry a text made of two counters, the name of the level and
 *   a message that depends on the kind of the entry found by func_01B3F8; a
 *   message of kind 2 is shown in a scrolling panel. When the picture set is
 *   loaded it draws the background picture and one small picture per listed
 *   level, and for the current level three shaded triangles from its slot to
 *   an enlarged picture whose position and size are interpolated by a counter.
 * Evidence: A neighbour function is the update of the same menu and uses the
 *   same list and counters. func_0ACCC8 fills a rectangle from a table id,
 *   func_12DE28 returns a text, func_0AB7B8 draws an image, and D_001EE2EC and
 *   D_001EE2F0 are the current value and the length of the interpolation. What
 *   the two numbers returned by func_027168 and func_027148 count is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0C1428; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0C1428 */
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

extern unsigned char D_001EE380;
extern int D_001EE384;
extern int D_001EE2F4;
extern void *D_001EE2FC;
extern unsigned short D_001EE2CC;
extern unsigned short D_001EE2D0;
extern unsigned short D_001EE2D4;
extern unsigned short D_001EE2D8;
extern unsigned short D_001EE2BC;
extern unsigned short D_001EE2C0;
extern unsigned short D_001EE2C4;
extern unsigned short D_001EE2C8;
extern int D_001EE2DC;
extern int D_001EE2E0;
extern int D_001EE2E4;
extern int D_001EE2E8;
extern int D_001EE2EC;
extern int D_001EE2F0;
extern Slot D_001EE328[];
extern List D_00314F40;
extern TextPanel D_00314FE8;
extern PictureSet *D_0031503C;
extern char D_00201BB8[];
extern char D_00201BC0[];

extern Item *func_0B89B0(void *list);
extern void func_0B8A08(void *list);
extern void func_0AD068(int id, unsigned int color, float depth);
extern int func_0ACCC8(unsigned int id, Rect *rect, float depth);
extern char *func_12DE28(int id);
extern void func_0A8118(short x, short y, char *text, float sx, float sy);
extern void func_0A96B8(short x, short y, char *text, float sx, float sy);
extern int func_0A6C40(Rect *rect);
extern int func_0A6C70(Rect *rect);
extern void func_0A8D50(short x, short y, char *text);
extern void func_0A9460(short x, short y, char *text);
extern void func_0A79C0(void);
extern void func_0A7668(void);
extern int func_027148(int index);
extern int func_027168(unsigned int index);
extern void func_0ABB10(int icon, Rect *rect, unsigned int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_0AB7B8(void *image, short x, short y, unsigned short width, unsigned short height, int color);
extern char *func_12D8C0(int id, int a);
extern Entry *func_01B3F8(int group);
extern void func_0A9AC0(TextPanel *panel);
extern void func_0A3E10(void);
extern void func_09EEC0(int a);

static inline int Blend(int from, int to)
{
    return from + (to - from) * D_001EE2EC / D_001EE2F0;
}

void func_0C1428(void)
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

    if (D_001EE380)
        return;
    item = func_0B89B0(&D_00314F40);
    func_0AD068(0x32, 0xFFFFFFFF, 0.0f);
    func_0ACCC8(0x1F4, &rect, 0.0f);
    func_0A8118(rect.x, rect.bottom, func_12DE28(0x223), 0.75f, 0.75f);
    func_0ACCC8(0x1F3, &rect, 0.0f);
    func_0A96B8(rect.right, rect.bottom, func_12DE28(0x1CA), 0.75f, 0.75f);
    func_0ACCC8(0x1F0, &rect, 0.0f);
    func_0A8D50(func_0A6C40(&rect), rect.bottom, func_12DE28(0x24E));
    func_0A79C0();
    func_0A7668();
    func_0B8A08(&D_00314F40);
    if (item != 0) {
        total = func_027148(item->id);
        if (total != 0) {
            done = func_027168(item->id);
            func_0ACCC8(0x1F2, &rect, 0.0f);
            func_0ABB10(7, &rect, 0xFFFFFFFF);
            sprintf(text, D_00201BB8, done, total);
            func_0ACCC8(0x1F1, &rect, 0.0f);
            func_0A8D50(func_0A6C40(&rect), func_0A6C70(&rect), text);
        }
    }
    if (D_001EE2F4 != 0)
        func_0AB7B8(D_001EE2FC, D_001EE2CC, D_001EE2D0, D_001EE2D4, D_001EE2D8, D_001EE384);
    if (item != 0) {
        func_0ACCC8(0x1EB, &rect, 0.0f);
        scrolls = 0;
        func_0A9460(rect.right, rect.bottom, func_12D8C0(item->id, 0));
        entry = func_01B3F8(item->id);
        if (entry != 0) {
            switch (entry->kind) {
            case 1:
                string = D_00201BC0;
                break;
            case 2:
                scrolls = 1;
                string = func_12DE28(entry->text);
                break;
            case 3:
                string = func_12DE28(0x307);
                break;
            default:
                string = func_12DE28(0x308);
                break;
            }
        } else {
            string = func_12DE28(0x308);
        }
        if (scrolls) {
            D_00314FE8.text = string;
            func_0A9AC0(&D_00314FE8);
        } else {
            func_0ACCC8(0x1EE, &rect, 0.0f);
            func_0A8D50(func_0A6C40(&rect), func_0A6C70(&rect), string);
        }
    }
    set = D_0031503C;
    if (set != 0) {
        if (set->pictures[0].image != 0)
            func_0AB7B8(set->pictures[0].image, D_001EE2BC, D_001EE2C0, D_001EE2C4, D_001EE2C8, D_001EE384);
        selected = -1;
        for (i = 0; i < D_00314F40.count; i++) {
            int slot = D_00314F40.items[i]->id - 1;
            void *image = set->pictures[D_001EE328[slot].picture].image;

            if (image != 0) {
                if (slot == D_001EE2E8)
                    selected = slot;
                else
                    func_0AB7B8(image, D_001EE328[slot].x, D_001EE328[slot].y, D_001EE328[slot].size, D_001EE328[slot].size, D_001EE384);
            }
        }
        if (selected != -1) {
            short x = Blend(D_001EE328[selected].x, D_001EE2DC);
            unsigned int y = Blend(D_001EE328[selected].y, D_001EE2E0);
            unsigned int size = Blend(D_001EE328[selected].size, D_001EE2E4);

            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0A3E10)(D_001EE328[selected].x, D_001EE328[selected].y, 0x30FFFFFF, x, y - size / 4, 0x00FFFFFF, x, y - size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0A3E10)(D_001EE328[selected].x, D_001EE328[selected].y, 0x30FFFFFF, x, y - size / 8, 0xFFFFFFFF, x, y + size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0A3E10)(D_001EE328[selected].x, D_001EE328[selected].y, 0x30FFFFFF, x, y + size / 4, 0x00FFFFFF, x, y + size / 8, 0xFFFFFFFF);
            func_09EEC0(9);
            func_0AB7B8(set->pictures[D_001EE328[selected].picture].image, x, y, size, size, D_001EE384);
        }
    }
}
