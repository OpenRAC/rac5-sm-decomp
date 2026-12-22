/* RAC5 role
 * Symbol: func_09C868
 * Name: DrawLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: high
 * Behavior: Draws the level select menu unless the global disable byte is
 *   set. It draws the title and the button texts, the list D_0019A800, and for
 *   the selected entry a text made of two counters, the name of the level and
 *   a message that depends on the kind of the entry found by func_018288; a
 *   message of kind 2 is shown in a scrolling panel. When the picture set is
 *   loaded it draws the background picture and one small picture per listed
 *   level, and for the current level three shaded triangles from its slot to
 *   an enlarged picture whose position and size are interpolated by a counter.
 * Evidence: A neighbour function is the update of the same menu and uses the
 *   same list and counters. func_0874F0 fills a rectangle from a table id,
 *   func_0E2118 returns a text, func_085FE0 draws an image, and D_0010F6C4 and
 *   D_0010F6C8 are the current value and the length of the interpolation. What
 *   the two numbers returned by func_022A40 and func_022A20 count is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x09C868; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x09C868 */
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

extern unsigned char D_0010F758;
extern int D_0010F75C;
extern int D_0010F6CC;
extern void *D_0010F6D4;
extern unsigned short D_0010F6A4;
extern unsigned short D_0010F6A8;
extern unsigned short D_0010F6AC;
extern unsigned short D_0010F6B0;
extern unsigned short D_0010F694;
extern unsigned short D_0010F698;
extern unsigned short D_0010F69C;
extern unsigned short D_0010F6A0;
extern int D_0010F6B4;
extern int D_0010F6B8;
extern int D_0010F6BC;
extern int D_0010F6C0;
extern int D_0010F6C4;
extern int D_0010F6C8;
extern Slot D_0010F700[];
extern List D_0019A800;
extern TextPanel D_0019A8A8;
extern PictureSet *D_0019A8FC;
extern char D_00128A78[];
extern char D_00128A80[];

extern Item *func_093988(void *list);
extern void func_0939E0(void *list);
extern void func_087890(int id, unsigned int color, float depth);
extern int func_0874F0(unsigned int id, Rect *rect, float depth);
extern char *func_0E2118(int id);
extern void func_082940(short x, short y, char *text, float sx, float sy);
extern void func_083EE0(short x, short y, char *text, float sx, float sy);
extern int func_081408(Rect *rect);
extern int func_081438(Rect *rect);
extern void func_083578(short x, short y, char *text);
extern void func_083C88(short x, short y, char *text);
extern void func_0821E8(void);
extern void func_081E90(void);
extern int func_022A20(int index);
extern int func_022A40(unsigned int index);
extern void func_086338(int icon, Rect *rect, unsigned int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_085FE0(void *image, short x, short y, unsigned short width, unsigned short height, int color);
extern char *func_0E1BB0(int id, int a);
extern Entry *func_018288(int group);
extern void func_0842E8(TextPanel *panel);
extern void func_07F0B8(void);
extern void func_07A2C8(int a);

static inline int Blend(int from, int to)
{
    return from + (to - from) * D_0010F6C4 / D_0010F6C8;
}

void func_09C868(void)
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

    if (D_0010F758)
        return;
    item = func_093988(&D_0019A800);
    func_087890(0x32, 0xFFFFFFFF, 0.0f);
    func_0874F0(0x1F4, &rect, 0.0f);
    func_082940(rect.x, rect.bottom, func_0E2118(0x223), 0.75f, 0.75f);
    func_0874F0(0x1F3, &rect, 0.0f);
    func_083EE0(rect.right, rect.bottom, func_0E2118(0x1CA), 0.75f, 0.75f);
    func_0874F0(0x1F0, &rect, 0.0f);
    func_083578(func_081408(&rect), rect.bottom, func_0E2118(0x24E));
    func_0821E8();
    func_081E90();
    func_0939E0(&D_0019A800);
    if (item != 0) {
        total = func_022A20(item->id);
        if (total != 0) {
            done = func_022A40(item->id);
            func_0874F0(0x1F2, &rect, 0.0f);
            func_086338(7, &rect, 0xFFFFFFFF);
            sprintf(text, D_00128A78, done, total);
            func_0874F0(0x1F1, &rect, 0.0f);
            func_083578(func_081408(&rect), func_081438(&rect), text);
        }
    }
    if (D_0010F6CC != 0)
        func_085FE0(D_0010F6D4, D_0010F6A4, D_0010F6A8, D_0010F6AC, D_0010F6B0, D_0010F75C);
    if (item != 0) {
        func_0874F0(0x1EB, &rect, 0.0f);
        scrolls = 0;
        func_083C88(rect.right, rect.bottom, func_0E1BB0(item->id, 0));
        entry = func_018288(item->id);
        if (entry != 0) {
            switch (entry->kind) {
            case 1:
                string = D_00128A80;
                break;
            case 2:
                scrolls = 1;
                string = func_0E2118(entry->text);
                break;
            case 3:
                string = func_0E2118(0x307);
                break;
            default:
                string = func_0E2118(0x308);
                break;
            }
        } else {
            string = func_0E2118(0x308);
        }
        if (scrolls) {
            D_0019A8A8.text = string;
            func_0842E8(&D_0019A8A8);
        } else {
            func_0874F0(0x1EE, &rect, 0.0f);
            func_083578(func_081408(&rect), func_081438(&rect), string);
        }
    }
    set = D_0019A8FC;
    if (set != 0) {
        if (set->pictures[0].image != 0)
            func_085FE0(set->pictures[0].image, D_0010F694, D_0010F698, D_0010F69C, D_0010F6A0, D_0010F75C);
        selected = -1;
        for (i = 0; i < D_0019A800.count; i++) {
            int slot = D_0019A800.items[i]->id - 1;
            void *image = set->pictures[D_0010F700[slot].picture].image;

            if (image != 0) {
                if (slot == D_0010F6C0)
                    selected = slot;
                else
                    func_085FE0(image, D_0010F700[slot].x, D_0010F700[slot].y, D_0010F700[slot].size, D_0010F700[slot].size, D_0010F75C);
            }
        }
        if (selected != -1) {
            short x = Blend(D_0010F700[selected].x, D_0010F6B4);
            unsigned int y = Blend(D_0010F700[selected].y, D_0010F6B8);
            unsigned int size = Blend(D_0010F700[selected].size, D_0010F6BC);

            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_07F0B8)(D_0010F700[selected].x, D_0010F700[selected].y, 0x30FFFFFF, x, y - size / 4, 0x00FFFFFF, x, y - size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_07F0B8)(D_0010F700[selected].x, D_0010F700[selected].y, 0x30FFFFFF, x, y - size / 8, 0xFFFFFFFF, x, y + size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_07F0B8)(D_0010F700[selected].x, D_0010F700[selected].y, 0x30FFFFFF, x, y + size / 4, 0x00FFFFFF, x, y + size / 8, 0xFFFFFFFF);
            func_07A2C8(9);
            func_085FE0(set->pictures[D_0010F700[selected].picture].image, x, y, size, size, D_0010F75C);
        }
    }
}
