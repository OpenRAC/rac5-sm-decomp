/* RAC5 role
 * Symbol: func_0C41D0
 * Name: DrawLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: high
 * Behavior: Draws the level select menu unless the global disable byte is
 *   set. It draws the title and the button texts, the list D_00332480, and for
 *   the selected entry a text made of two counters, the name of the level and
 *   a message that depends on the kind of the entry found by func_01B4E0; a
 *   message of kind 2 is shown in a scrolling panel. When the picture set is
 *   loaded it draws the background picture and one small picture per listed
 *   level, and for the current level three shaded triangles from its slot to
 *   an enlarged picture whose position and size are interpolated by a counter.
 * Evidence: A neighbour function is the update of the same menu and uses the
 *   same list and counters. func_0AF820 fills a rectangle from a table id,
 *   func_130310 returns a text, func_0AE310 draws an image, and D_00207F6C and
 *   D_00207F70 are the current value and the length of the interpolation. What
 *   the two numbers returned by func_027C58 and func_027C38 count is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0C41D0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0C41D0 */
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

extern unsigned char D_00208000;
extern int D_00208004;
extern int D_00207F74;
extern void *D_00207F7C;
extern unsigned short D_00207F4C;
extern unsigned short D_00207F50;
extern unsigned short D_00207F54;
extern unsigned short D_00207F58;
extern unsigned short D_00207F3C;
extern unsigned short D_00207F40;
extern unsigned short D_00207F44;
extern unsigned short D_00207F48;
extern int D_00207F5C;
extern int D_00207F60;
extern int D_00207F64;
extern int D_00207F68;
extern int D_00207F6C;
extern int D_00207F70;
extern Slot D_00207FA8[];
extern List D_00332480;
extern TextPanel D_00332528;
extern PictureSet *D_0033257C;
extern char D_0021BC38[];
extern char D_0021BC40[];

extern Item *func_0BB750(void *list);
extern void func_0BB7A8(void *list);
extern void func_0AFBC0(int id, unsigned int color, float depth);
extern int func_0AF820(unsigned int id, Rect *rect, float depth);
extern char *func_130310(int id);
extern void func_0AAC70(short x, short y, char *text, float sx, float sy);
extern void func_0AC210(short x, short y, char *text, float sx, float sy);
extern int func_0A9798(Rect *rect);
extern int func_0A97C8(Rect *rect);
extern void func_0AB8A8(short x, short y, char *text);
extern void func_0ABFB8(short x, short y, char *text);
extern void func_0AA518(void);
extern void func_0AA1C0(void);
extern int func_027C38(int index);
extern int func_027C58(unsigned int index);
extern void func_0AE668(int icon, Rect *rect, unsigned int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_0AE310(void *image, short x, short y, unsigned short width, unsigned short height, int color);
extern char *func_12FDA8(int id, int a);
extern Entry *func_01B4E0(int group);
extern void func_0AC618(TextPanel *panel);
extern void func_0A6968(void);
extern void func_0A1A28(int a);

static inline int Blend(int from, int to)
{
    return from + (to - from) * D_00207F6C / D_00207F70;
}

void func_0C41D0(void)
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

    if (D_00208000)
        return;
    item = func_0BB750(&D_00332480);
    func_0AFBC0(0x32, 0xFFFFFFFF, 0.0f);
    func_0AF820(0x1F4, &rect, 0.0f);
    func_0AAC70(rect.x, rect.bottom, func_130310(0x223), 0.75f, 0.75f);
    func_0AF820(0x1F3, &rect, 0.0f);
    func_0AC210(rect.right, rect.bottom, func_130310(0x1CA), 0.75f, 0.75f);
    func_0AF820(0x1F0, &rect, 0.0f);
    func_0AB8A8(func_0A9798(&rect), rect.bottom, func_130310(0x24E));
    func_0AA518();
    func_0AA1C0();
    func_0BB7A8(&D_00332480);
    if (item != 0) {
        total = func_027C38(item->id);
        if (total != 0) {
            done = func_027C58(item->id);
            func_0AF820(0x1F2, &rect, 0.0f);
            func_0AE668(7, &rect, 0xFFFFFFFF);
            sprintf(text, D_0021BC38, done, total);
            func_0AF820(0x1F1, &rect, 0.0f);
            func_0AB8A8(func_0A9798(&rect), func_0A97C8(&rect), text);
        }
    }
    if (D_00207F74 != 0)
        func_0AE310(D_00207F7C, D_00207F4C, D_00207F50, D_00207F54, D_00207F58, D_00208004);
    if (item != 0) {
        func_0AF820(0x1EB, &rect, 0.0f);
        scrolls = 0;
        func_0ABFB8(rect.right, rect.bottom, func_12FDA8(item->id, 0));
        entry = func_01B4E0(item->id);
        if (entry != 0) {
            switch (entry->kind) {
            case 1:
                string = D_0021BC40;
                break;
            case 2:
                scrolls = 1;
                string = func_130310(entry->text);
                break;
            case 3:
                string = func_130310(0x307);
                break;
            default:
                string = func_130310(0x308);
                break;
            }
        } else {
            string = func_130310(0x308);
        }
        if (scrolls) {
            D_00332528.text = string;
            func_0AC618(&D_00332528);
        } else {
            func_0AF820(0x1EE, &rect, 0.0f);
            func_0AB8A8(func_0A9798(&rect), func_0A97C8(&rect), string);
        }
    }
    set = D_0033257C;
    if (set != 0) {
        if (set->pictures[0].image != 0)
            func_0AE310(set->pictures[0].image, D_00207F3C, D_00207F40, D_00207F44, D_00207F48, D_00208004);
        selected = -1;
        for (i = 0; i < D_00332480.count; i++) {
            int slot = D_00332480.items[i]->id - 1;
            void *image = set->pictures[D_00207FA8[slot].picture].image;

            if (image != 0) {
                if (slot == D_00207F68)
                    selected = slot;
                else
                    func_0AE310(image, D_00207FA8[slot].x, D_00207FA8[slot].y, D_00207FA8[slot].size, D_00207FA8[slot].size, D_00208004);
            }
        }
        if (selected != -1) {
            short x = Blend(D_00207FA8[selected].x, D_00207F5C);
            unsigned int y = Blend(D_00207FA8[selected].y, D_00207F60);
            unsigned int size = Blend(D_00207FA8[selected].size, D_00207F64);

            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0A6968)(D_00207FA8[selected].x, D_00207FA8[selected].y, 0x30FFFFFF, x, y - size / 4, 0x00FFFFFF, x, y - size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0A6968)(D_00207FA8[selected].x, D_00207FA8[selected].y, 0x30FFFFFF, x, y - size / 8, 0xFFFFFFFF, x, y + size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0A6968)(D_00207FA8[selected].x, D_00207FA8[selected].y, 0x30FFFFFF, x, y + size / 4, 0x00FFFFFF, x, y + size / 8, 0xFFFFFFFF);
            func_0A1A28(9);
            func_0AE310(set->pictures[D_00207FA8[selected].picture].image, x, y, size, size, D_00208004);
        }
    }
}
