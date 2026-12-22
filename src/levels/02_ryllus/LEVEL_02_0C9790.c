/* RAC5 role
 * Symbol: func_0C9790
 * Name: DrawLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: high
 * Behavior: Draws the level select menu unless the global disable byte is
 *   set. It draws the title and the button texts, the list D_00340580, and for
 *   the selected entry a text made of two counters, the name of the level and
 *   a message that depends on the kind of the entry found by func_01C7C0; a
 *   message of kind 2 is shown in a scrolling panel. When the picture set is
 *   loaded it draws the background picture and one small picture per listed
 *   level, and for the current level three shaded triangles from its slot to
 *   an enlarged picture whose position and size are interpolated by a counter.
 * Evidence: A neighbour function is the update of the same menu and uses the
 *   same list and counters. func_0B5018 fills a rectangle from a table id,
 *   func_138860 returns a text, func_0B3B08 draws an image, and D_00213F2C and
 *   D_00213F30 are the current value and the length of the interpolation. What
 *   the two numbers returned by func_028B38 and func_028B18 count is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0C9790; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0C9790 */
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

extern unsigned char D_00213FC0;
extern int D_00213FC4;
extern int D_00213F34;
extern void *D_00213F3C;
extern unsigned short D_00213F0C;
extern unsigned short D_00213F10;
extern unsigned short D_00213F14;
extern unsigned short D_00213F18;
extern unsigned short D_00213EFC;
extern unsigned short D_00213F00;
extern unsigned short D_00213F04;
extern unsigned short D_00213F08;
extern int D_00213F1C;
extern int D_00213F20;
extern int D_00213F24;
extern int D_00213F28;
extern int D_00213F2C;
extern int D_00213F30;
extern Slot D_00213F68[];
extern List D_00340580;
extern TextPanel D_00340628;
extern PictureSet *D_0034067C;
extern char D_00227C38[];
extern char D_00227C40[];

extern Item *func_0C0D18(void *list);
extern void func_0C0D70(void *list);
extern void func_0B53B8(int id, unsigned int color, float depth);
extern int func_0B5018(unsigned int id, Rect *rect, float depth);
extern char *func_138860(int id);
extern void func_0B0468(short x, short y, char *text, float sx, float sy);
extern void func_0B1A08(short x, short y, char *text, float sx, float sy);
extern int func_0AEF90(Rect *rect);
extern int func_0AEFC0(Rect *rect);
extern void func_0B10A0(short x, short y, char *text);
extern void func_0B17B0(short x, short y, char *text);
extern void func_0AFD10(void);
extern void func_0AF9B8(void);
extern int func_028B18(int index);
extern int func_028B38(unsigned int index);
extern void func_0B3E60(int icon, Rect *rect, unsigned int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_0B3B08(void *image, short x, short y, unsigned short width, unsigned short height, int color);
extern char *func_1382F8(int id, int a);
extern Entry *func_01C7C0(int group);
extern void func_0B1E10(TextPanel *panel);
extern void func_0AC160(void);
extern void func_0A7220(int a);

static inline int Blend(int from, int to)
{
    return from + (to - from) * D_00213F2C / D_00213F30;
}

void func_0C9790(void)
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

    if (D_00213FC0)
        return;
    item = func_0C0D18(&D_00340580);
    func_0B53B8(0x32, 0xFFFFFFFF, 0.0f);
    func_0B5018(0x1F4, &rect, 0.0f);
    func_0B0468(rect.x, rect.bottom, func_138860(0x223), 0.75f, 0.75f);
    func_0B5018(0x1F3, &rect, 0.0f);
    func_0B1A08(rect.right, rect.bottom, func_138860(0x1CA), 0.75f, 0.75f);
    func_0B5018(0x1F0, &rect, 0.0f);
    func_0B10A0(func_0AEF90(&rect), rect.bottom, func_138860(0x24E));
    func_0AFD10();
    func_0AF9B8();
    func_0C0D70(&D_00340580);
    if (item != 0) {
        total = func_028B18(item->id);
        if (total != 0) {
            done = func_028B38(item->id);
            func_0B5018(0x1F2, &rect, 0.0f);
            func_0B3E60(7, &rect, 0xFFFFFFFF);
            sprintf(text, D_00227C38, done, total);
            func_0B5018(0x1F1, &rect, 0.0f);
            func_0B10A0(func_0AEF90(&rect), func_0AEFC0(&rect), text);
        }
    }
    if (D_00213F34 != 0)
        func_0B3B08(D_00213F3C, D_00213F0C, D_00213F10, D_00213F14, D_00213F18, D_00213FC4);
    if (item != 0) {
        func_0B5018(0x1EB, &rect, 0.0f);
        scrolls = 0;
        func_0B17B0(rect.right, rect.bottom, func_1382F8(item->id, 0));
        entry = func_01C7C0(item->id);
        if (entry != 0) {
            switch (entry->kind) {
            case 1:
                string = D_00227C40;
                break;
            case 2:
                scrolls = 1;
                string = func_138860(entry->text);
                break;
            case 3:
                string = func_138860(0x307);
                break;
            default:
                string = func_138860(0x308);
                break;
            }
        } else {
            string = func_138860(0x308);
        }
        if (scrolls) {
            D_00340628.text = string;
            func_0B1E10(&D_00340628);
        } else {
            func_0B5018(0x1EE, &rect, 0.0f);
            func_0B10A0(func_0AEF90(&rect), func_0AEFC0(&rect), string);
        }
    }
    set = D_0034067C;
    if (set != 0) {
        if (set->pictures[0].image != 0)
            func_0B3B08(set->pictures[0].image, D_00213EFC, D_00213F00, D_00213F04, D_00213F08, D_00213FC4);
        selected = -1;
        for (i = 0; i < D_00340580.count; i++) {
            int slot = D_00340580.items[i]->id - 1;
            void *image = set->pictures[D_00213F68[slot].picture].image;

            if (image != 0) {
                if (slot == D_00213F28)
                    selected = slot;
                else
                    func_0B3B08(image, D_00213F68[slot].x, D_00213F68[slot].y, D_00213F68[slot].size, D_00213F68[slot].size, D_00213FC4);
            }
        }
        if (selected != -1) {
            short x = Blend(D_00213F68[selected].x, D_00213F1C);
            unsigned int y = Blend(D_00213F68[selected].y, D_00213F20);
            unsigned int size = Blend(D_00213F68[selected].size, D_00213F24);

            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0AC160)(D_00213F68[selected].x, D_00213F68[selected].y, 0x30FFFFFF, x, y - size / 4, 0x00FFFFFF, x, y - size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0AC160)(D_00213F68[selected].x, D_00213F68[selected].y, 0x30FFFFFF, x, y - size / 8, 0xFFFFFFFF, x, y + size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0AC160)(D_00213F68[selected].x, D_00213F68[selected].y, 0x30FFFFFF, x, y + size / 4, 0x00FFFFFF, x, y + size / 8, 0xFFFFFFFF);
            func_0A7220(9);
            func_0B3B08(set->pictures[D_00213F68[selected].picture].image, x, y, size, size, D_00213FC4);
        }
    }
}
