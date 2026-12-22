/* RAC5 role
 * Symbol: func_0B1310
 * Name: DrawLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: high
 * Behavior: Draws the level select menu unless the global disable byte is
 *   set. It draws the title and the button texts, the list D_00277340, and for
 *   the selected entry a text made of two counters, the name of the level and
 *   a message that depends on the kind of the entry found by func_019B18; a
 *   message of kind 2 is shown in a scrolling panel. When the picture set is
 *   loaded it draws the background picture and one small picture per listed
 *   level, and for the current level three shaded triangles from its slot to
 *   an enlarged picture whose position and size are interpolated by a counter.
 * Evidence: A neighbour function is the update of the same menu and uses the
 *   same list and counters. func_09BE08 fills a rectangle from a table id,
 *   func_10DFE0 returns a text, func_09A8F8 draws an image, and D_001AE464 and
 *   D_001AE468 are the current value and the length of the interpolation. What
 *   the two numbers returned by func_0254D0 and func_0254B0 count is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0B1310; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0B1310 */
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

extern unsigned char D_001AE4F8;
extern int D_001AE4FC;
extern int D_001AE46C;
extern void *D_001AE474;
extern unsigned short D_001AE444;
extern unsigned short D_001AE448;
extern unsigned short D_001AE44C;
extern unsigned short D_001AE450;
extern unsigned short D_001AE434;
extern unsigned short D_001AE438;
extern unsigned short D_001AE43C;
extern unsigned short D_001AE440;
extern int D_001AE454;
extern int D_001AE458;
extern int D_001AE45C;
extern int D_001AE460;
extern int D_001AE464;
extern int D_001AE468;
extern Slot D_001AE4A0[];
extern List D_00277340;
extern TextPanel D_002773E8;
extern PictureSet *D_0027743C;
extern char D_001C8F78[];
extern char D_001C8F80[];

extern Item *func_0A8430(void *list);
extern void func_0A8488(void *list);
extern void func_09C1A8(int id, unsigned int color, float depth);
extern int func_09BE08(unsigned int id, Rect *rect, float depth);
extern char *func_10DFE0(int id);
extern void func_097258(short x, short y, char *text, float sx, float sy);
extern void func_0987F8(short x, short y, char *text, float sx, float sy);
extern int func_095D20(Rect *rect);
extern int func_095D50(Rect *rect);
extern void func_097E90(short x, short y, char *text);
extern void func_0985A0(short x, short y, char *text);
extern void func_096B00(void);
extern void func_0967A8(void);
extern int func_0254B0(int index);
extern int func_0254D0(unsigned int index);
extern void func_09AC50(int icon, Rect *rect, unsigned int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_09A8F8(void *image, short x, short y, unsigned short width, unsigned short height, int color);
extern char *func_10DA78(int id, int a);
extern Entry *func_019B18(int group);
extern void func_098C00(TextPanel *panel);
extern void func_0939D0(void);
extern void func_08EBE0(int a);

static inline int Blend(int from, int to)
{
    return from + (to - from) * D_001AE464 / D_001AE468;
}

void func_0B1310(void)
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

    if (D_001AE4F8)
        return;
    item = func_0A8430(&D_00277340);
    func_09C1A8(0x32, 0xFFFFFFFF, 0.0f);
    func_09BE08(0x1F4, &rect, 0.0f);
    func_097258(rect.x, rect.bottom, func_10DFE0(0x223), 0.75f, 0.75f);
    func_09BE08(0x1F3, &rect, 0.0f);
    func_0987F8(rect.right, rect.bottom, func_10DFE0(0x1CA), 0.75f, 0.75f);
    func_09BE08(0x1F0, &rect, 0.0f);
    func_097E90(func_095D20(&rect), rect.bottom, func_10DFE0(0x24E));
    func_096B00();
    func_0967A8();
    func_0A8488(&D_00277340);
    if (item != 0) {
        total = func_0254B0(item->id);
        if (total != 0) {
            done = func_0254D0(item->id);
            func_09BE08(0x1F2, &rect, 0.0f);
            func_09AC50(7, &rect, 0xFFFFFFFF);
            sprintf(text, D_001C8F78, done, total);
            func_09BE08(0x1F1, &rect, 0.0f);
            func_097E90(func_095D20(&rect), func_095D50(&rect), text);
        }
    }
    if (D_001AE46C != 0)
        func_09A8F8(D_001AE474, D_001AE444, D_001AE448, D_001AE44C, D_001AE450, D_001AE4FC);
    if (item != 0) {
        func_09BE08(0x1EB, &rect, 0.0f);
        scrolls = 0;
        func_0985A0(rect.right, rect.bottom, func_10DA78(item->id, 0));
        entry = func_019B18(item->id);
        if (entry != 0) {
            switch (entry->kind) {
            case 1:
                string = D_001C8F80;
                break;
            case 2:
                scrolls = 1;
                string = func_10DFE0(entry->text);
                break;
            case 3:
                string = func_10DFE0(0x307);
                break;
            default:
                string = func_10DFE0(0x308);
                break;
            }
        } else {
            string = func_10DFE0(0x308);
        }
        if (scrolls) {
            D_002773E8.text = string;
            func_098C00(&D_002773E8);
        } else {
            func_09BE08(0x1EE, &rect, 0.0f);
            func_097E90(func_095D20(&rect), func_095D50(&rect), string);
        }
    }
    set = D_0027743C;
    if (set != 0) {
        if (set->pictures[0].image != 0)
            func_09A8F8(set->pictures[0].image, D_001AE434, D_001AE438, D_001AE43C, D_001AE440, D_001AE4FC);
        selected = -1;
        for (i = 0; i < D_00277340.count; i++) {
            int slot = D_00277340.items[i]->id - 1;
            void *image = set->pictures[D_001AE4A0[slot].picture].image;

            if (image != 0) {
                if (slot == D_001AE460)
                    selected = slot;
                else
                    func_09A8F8(image, D_001AE4A0[slot].x, D_001AE4A0[slot].y, D_001AE4A0[slot].size, D_001AE4A0[slot].size, D_001AE4FC);
            }
        }
        if (selected != -1) {
            short x = Blend(D_001AE4A0[selected].x, D_001AE454);
            unsigned int y = Blend(D_001AE4A0[selected].y, D_001AE458);
            unsigned int size = Blend(D_001AE4A0[selected].size, D_001AE45C);

            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0939D0)(D_001AE4A0[selected].x, D_001AE4A0[selected].y, 0x30FFFFFF, x, y - size / 4, 0x00FFFFFF, x, y - size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0939D0)(D_001AE4A0[selected].x, D_001AE4A0[selected].y, 0x30FFFFFF, x, y - size / 8, 0xFFFFFFFF, x, y + size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0939D0)(D_001AE4A0[selected].x, D_001AE4A0[selected].y, 0x30FFFFFF, x, y + size / 4, 0x00FFFFFF, x, y + size / 8, 0xFFFFFFFF);
            func_08EBE0(9);
            func_09A8F8(set->pictures[D_001AE4A0[selected].picture].image, x, y, size, size, D_001AE4FC);
        }
    }
}
