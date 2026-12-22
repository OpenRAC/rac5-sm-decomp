/* RAC5 role
 * Symbol: func_0C2E80
 * Name: DrawLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: high
 * Behavior: Draws the level select menu unless the global disable byte is
 *   set. It draws the title and the button texts, the list D_00329080, and for
 *   the selected entry a text made of two counters, the name of the level and
 *   a message that depends on the kind of the entry found by func_01BE60; a
 *   message of kind 2 is shown in a scrolling panel. When the picture set is
 *   loaded it draws the background picture and one small picture per listed
 *   level, and for the current level three shaded triangles from its slot to
 *   an enlarged picture whose position and size are interpolated by a counter.
 * Evidence: A neighbour function is the update of the same menu and uses the
 *   same list and counters. func_0AE708 fills a rectangle from a table id,
 *   func_1324B0 returns a text, func_0AD1F8 draws an image, and D_001FEF6C and
 *   D_001FEF70 are the current value and the length of the interpolation. What
 *   the two numbers returned by func_028350 and func_028330 count is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0C2E80; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0C2E80 */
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

extern unsigned char D_001FF000;
extern int D_001FF004;
extern int D_001FEF74;
extern void *D_001FEF7C;
extern unsigned short D_001FEF4C;
extern unsigned short D_001FEF50;
extern unsigned short D_001FEF54;
extern unsigned short D_001FEF58;
extern unsigned short D_001FEF3C;
extern unsigned short D_001FEF40;
extern unsigned short D_001FEF44;
extern unsigned short D_001FEF48;
extern int D_001FEF5C;
extern int D_001FEF60;
extern int D_001FEF64;
extern int D_001FEF68;
extern int D_001FEF6C;
extern int D_001FEF70;
extern Slot D_001FEFA8[];
extern List D_00329080;
extern TextPanel D_00329128;
extern PictureSet *D_0032917C;
extern char D_00212CB8[];
extern char D_00212CC0[];

extern Item *func_0BA408(void *list);
extern void func_0BA460(void *list);
extern void func_0AEAA8(int id, unsigned int color, float depth);
extern int func_0AE708(unsigned int id, Rect *rect, float depth);
extern char *func_1324B0(int id);
extern void func_0A9B58(short x, short y, char *text, float sx, float sy);
extern void func_0AB0F8(short x, short y, char *text, float sx, float sy);
extern int func_0A8680(Rect *rect);
extern int func_0A86B0(Rect *rect);
extern void func_0AA790(short x, short y, char *text);
extern void func_0AAEA0(short x, short y, char *text);
extern void func_0A9400(void);
extern void func_0A90A8(void);
extern int func_028330(int index);
extern int func_028350(unsigned int index);
extern void func_0AD550(int icon, Rect *rect, unsigned int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_0AD1F8(void *image, short x, short y, unsigned short width, unsigned short height, int color);
extern char *func_131F48(int id, int a);
extern Entry *func_01BE60(int group);
extern void func_0AB500(TextPanel *panel);
extern void func_0A5850(void);
extern void func_0A0908(int a);

static inline int Blend(int from, int to)
{
    return from + (to - from) * D_001FEF6C / D_001FEF70;
}

void func_0C2E80(void)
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

    if (D_001FF000)
        return;
    item = func_0BA408(&D_00329080);
    func_0AEAA8(0x32, 0xFFFFFFFF, 0.0f);
    func_0AE708(0x1F4, &rect, 0.0f);
    func_0A9B58(rect.x, rect.bottom, func_1324B0(0x223), 0.75f, 0.75f);
    func_0AE708(0x1F3, &rect, 0.0f);
    func_0AB0F8(rect.right, rect.bottom, func_1324B0(0x1CA), 0.75f, 0.75f);
    func_0AE708(0x1F0, &rect, 0.0f);
    func_0AA790(func_0A8680(&rect), rect.bottom, func_1324B0(0x24E));
    func_0A9400();
    func_0A90A8();
    func_0BA460(&D_00329080);
    if (item != 0) {
        total = func_028330(item->id);
        if (total != 0) {
            done = func_028350(item->id);
            func_0AE708(0x1F2, &rect, 0.0f);
            func_0AD550(7, &rect, 0xFFFFFFFF);
            sprintf(text, D_00212CB8, done, total);
            func_0AE708(0x1F1, &rect, 0.0f);
            func_0AA790(func_0A8680(&rect), func_0A86B0(&rect), text);
        }
    }
    if (D_001FEF74 != 0)
        func_0AD1F8(D_001FEF7C, D_001FEF4C, D_001FEF50, D_001FEF54, D_001FEF58, D_001FF004);
    if (item != 0) {
        func_0AE708(0x1EB, &rect, 0.0f);
        scrolls = 0;
        func_0AAEA0(rect.right, rect.bottom, func_131F48(item->id, 0));
        entry = func_01BE60(item->id);
        if (entry != 0) {
            switch (entry->kind) {
            case 1:
                string = D_00212CC0;
                break;
            case 2:
                scrolls = 1;
                string = func_1324B0(entry->text);
                break;
            case 3:
                string = func_1324B0(0x307);
                break;
            default:
                string = func_1324B0(0x308);
                break;
            }
        } else {
            string = func_1324B0(0x308);
        }
        if (scrolls) {
            D_00329128.text = string;
            func_0AB500(&D_00329128);
        } else {
            func_0AE708(0x1EE, &rect, 0.0f);
            func_0AA790(func_0A8680(&rect), func_0A86B0(&rect), string);
        }
    }
    set = D_0032917C;
    if (set != 0) {
        if (set->pictures[0].image != 0)
            func_0AD1F8(set->pictures[0].image, D_001FEF3C, D_001FEF40, D_001FEF44, D_001FEF48, D_001FF004);
        selected = -1;
        for (i = 0; i < D_00329080.count; i++) {
            int slot = D_00329080.items[i]->id - 1;
            void *image = set->pictures[D_001FEFA8[slot].picture].image;

            if (image != 0) {
                if (slot == D_001FEF68)
                    selected = slot;
                else
                    func_0AD1F8(image, D_001FEFA8[slot].x, D_001FEFA8[slot].y, D_001FEFA8[slot].size, D_001FEFA8[slot].size, D_001FF004);
            }
        }
        if (selected != -1) {
            short x = Blend(D_001FEFA8[selected].x, D_001FEF5C);
            unsigned int y = Blend(D_001FEFA8[selected].y, D_001FEF60);
            unsigned int size = Blend(D_001FEFA8[selected].size, D_001FEF64);

            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0A5850)(D_001FEFA8[selected].x, D_001FEFA8[selected].y, 0x30FFFFFF, x, y - size / 4, 0x00FFFFFF, x, y - size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0A5850)(D_001FEFA8[selected].x, D_001FEFA8[selected].y, 0x30FFFFFF, x, y - size / 8, 0xFFFFFFFF, x, y + size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0A5850)(D_001FEFA8[selected].x, D_001FEFA8[selected].y, 0x30FFFFFF, x, y + size / 4, 0x00FFFFFF, x, y + size / 8, 0xFFFFFFFF);
            func_0A0908(9);
            func_0AD1F8(set->pictures[D_001FEFA8[selected].picture].image, x, y, size, size, D_001FF004);
        }
    }
}
