/* RAC5 role
 * Symbol: func_0BD780
 * Name: DrawLevelSelectMenu
 * Kind: descriptive
 * Subsystem: Menu / Level select
 * Confidence: high
 * Behavior: Draws the level select menu unless the global disable byte is
 *   set. It draws the title and the button texts, the list D_00315E00, and for
 *   the selected entry a text made of two counters, the name of the level and
 *   a message that depends on the kind of the entry found by func_01A660; a
 *   message of kind 2 is shown in a scrolling panel. When the picture set is
 *   loaded it draws the background picture and one small picture per listed
 *   level, and for the current level three shaded triangles from its slot to
 *   an enlarged picture whose position and size are interpolated by a counter.
 * Evidence: A neighbour function is the update of the same menu and uses the
 *   same list and counters. func_0A8ED8 fills a rectangle from a table id,
 *   func_128B80 returns a text, func_0A79C8 draws an image, and D_001EDE6C and
 *   D_001EDE70 are the current value and the length of the interpolation. What
 *   the two numbers returned by func_026900 and func_0268E0 count is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0BD780; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0BD780 */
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

extern unsigned char D_001EDF00;
extern int D_001EDF04;
extern int D_001EDE74;
extern void *D_001EDE7C;
extern unsigned short D_001EDE4C;
extern unsigned short D_001EDE50;
extern unsigned short D_001EDE54;
extern unsigned short D_001EDE58;
extern unsigned short D_001EDE3C;
extern unsigned short D_001EDE40;
extern unsigned short D_001EDE44;
extern unsigned short D_001EDE48;
extern int D_001EDE5C;
extern int D_001EDE60;
extern int D_001EDE64;
extern int D_001EDE68;
extern int D_001EDE6C;
extern int D_001EDE70;
extern Slot D_001EDEA8[];
extern List D_00315E00;
extern TextPanel D_00315EA8;
extern PictureSet *D_00315EFC;
extern char D_00201B38[];
extern char D_00201B40[];

extern Item *func_0B4D08(void *list);
extern void func_0B4D60(void *list);
extern void func_0A9278(int id, unsigned int color, float depth);
extern int func_0A8ED8(unsigned int id, Rect *rect, float depth);
extern char *func_128B80(int id);
extern void func_0A4328(short x, short y, char *text, float sx, float sy);
extern void func_0A58C8(short x, short y, char *text, float sx, float sy);
extern int func_0A2E50(Rect *rect);
extern int func_0A2E80(Rect *rect);
extern void func_0A4F60(short x, short y, char *text);
extern void func_0A5670(short x, short y, char *text);
extern void func_0A3BD0(void);
extern void func_0A3878(void);
extern int func_0268E0(int index);
extern int func_026900(unsigned int index);
extern void func_0A7D20(int icon, Rect *rect, unsigned int color);
extern int sprintf(char *text, const char *format, ...);
extern void func_0A79C8(void *image, short x, short y, unsigned short width, unsigned short height, int color);
extern char *func_128618(int id, int a);
extern Entry *func_01A660(int group);
extern void func_0A5CD0(TextPanel *panel);
extern void func_0A0020(void);
extern void func_09B0E0(int a);

static inline int Blend(int from, int to)
{
    return from + (to - from) * D_001EDE6C / D_001EDE70;
}

void func_0BD780(void)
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

    if (D_001EDF00)
        return;
    item = func_0B4D08(&D_00315E00);
    func_0A9278(0x32, 0xFFFFFFFF, 0.0f);
    func_0A8ED8(0x1F4, &rect, 0.0f);
    func_0A4328(rect.x, rect.bottom, func_128B80(0x223), 0.75f, 0.75f);
    func_0A8ED8(0x1F3, &rect, 0.0f);
    func_0A58C8(rect.right, rect.bottom, func_128B80(0x1CA), 0.75f, 0.75f);
    func_0A8ED8(0x1F0, &rect, 0.0f);
    func_0A4F60(func_0A2E50(&rect), rect.bottom, func_128B80(0x24E));
    func_0A3BD0();
    func_0A3878();
    func_0B4D60(&D_00315E00);
    if (item != 0) {
        total = func_0268E0(item->id);
        if (total != 0) {
            done = func_026900(item->id);
            func_0A8ED8(0x1F2, &rect, 0.0f);
            func_0A7D20(7, &rect, 0xFFFFFFFF);
            sprintf(text, D_00201B38, done, total);
            func_0A8ED8(0x1F1, &rect, 0.0f);
            func_0A4F60(func_0A2E50(&rect), func_0A2E80(&rect), text);
        }
    }
    if (D_001EDE74 != 0)
        func_0A79C8(D_001EDE7C, D_001EDE4C, D_001EDE50, D_001EDE54, D_001EDE58, D_001EDF04);
    if (item != 0) {
        func_0A8ED8(0x1EB, &rect, 0.0f);
        scrolls = 0;
        func_0A5670(rect.right, rect.bottom, func_128618(item->id, 0));
        entry = func_01A660(item->id);
        if (entry != 0) {
            switch (entry->kind) {
            case 1:
                string = D_00201B40;
                break;
            case 2:
                scrolls = 1;
                string = func_128B80(entry->text);
                break;
            case 3:
                string = func_128B80(0x307);
                break;
            default:
                string = func_128B80(0x308);
                break;
            }
        } else {
            string = func_128B80(0x308);
        }
        if (scrolls) {
            D_00315EA8.text = string;
            func_0A5CD0(&D_00315EA8);
        } else {
            func_0A8ED8(0x1EE, &rect, 0.0f);
            func_0A4F60(func_0A2E50(&rect), func_0A2E80(&rect), string);
        }
    }
    set = D_00315EFC;
    if (set != 0) {
        if (set->pictures[0].image != 0)
            func_0A79C8(set->pictures[0].image, D_001EDE3C, D_001EDE40, D_001EDE44, D_001EDE48, D_001EDF04);
        selected = -1;
        for (i = 0; i < D_00315E00.count; i++) {
            int slot = D_00315E00.items[i]->id - 1;
            void *image = set->pictures[D_001EDEA8[slot].picture].image;

            if (image != 0) {
                if (slot == D_001EDE68)
                    selected = slot;
                else
                    func_0A79C8(image, D_001EDEA8[slot].x, D_001EDEA8[slot].y, D_001EDEA8[slot].size, D_001EDEA8[slot].size, D_001EDF04);
            }
        }
        if (selected != -1) {
            short x = Blend(D_001EDEA8[selected].x, D_001EDE5C);
            unsigned int y = Blend(D_001EDEA8[selected].y, D_001EDE60);
            unsigned int size = Blend(D_001EDEA8[selected].size, D_001EDE64);

            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0A0020)(D_001EDEA8[selected].x, D_001EDEA8[selected].y, 0x30FFFFFF, x, y - size / 4, 0x00FFFFFF, x, y - size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0A0020)(D_001EDEA8[selected].x, D_001EDEA8[selected].y, 0x30FFFFFF, x, y - size / 8, 0xFFFFFFFF, x, y + size / 8, 0xFFFFFFFF);
            ((void (*)(short x0, short y0, unsigned int color0, short x1, short y1, unsigned int color1, short x2, short y2, unsigned int color2))func_0A0020)(D_001EDEA8[selected].x, D_001EDEA8[selected].y, 0x30FFFFFF, x, y + size / 4, 0x00FFFFFF, x, y + size / 8, 0xFFFFFFFF);
            func_09B0E0(9);
            func_0A79C8(set->pictures[D_001EDEA8[selected].picture].image, x, y, size, size, D_001EDF04);
        }
    }
}
