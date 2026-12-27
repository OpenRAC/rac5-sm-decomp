/* RAC5 role
 * Symbol: func_0AFF58
 * Name: DrawQuickSelectPage
 * Kind: inferred
 * Subsystem: Pause menu / Quick select
 * Confidence: medium
 * Behavior: Draws the menu page that assigns items to the two quick select
 *   groups of four slots. It switches the frame sprites, draws the sprite
 *   under the cursor, writes the button captions, which are grey when the item
 *   under the cursor cannot be used, then shows the name, the description or
 *   the status line of that item, the icons of all slots and the sprite of the
 *   target slot. It ends with the page's scene drawing in func_0AF400.
 * Evidence: D_0015E248 is a table of two groups of four item numbers read
 *   with the cursor values D_0015E1DC and D_0015E1D8; func_01F4A8 returns the
 *   item text record and func_01FD00 and func_01FD28 test the state of the
 *   item; func_109980 returns localized text. The meaning of the flag
 *   D_0015E1EC (it disables the slots and shows the description) is only
 *   partly known.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B0BF8
 */

/* LEVEL_22.REL:0x0B0BF8 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

typedef struct {
    int id;
    char pad04[0xC];
    int name;
    int description;
    int icon;
} ItemInfo;

typedef struct {
    char pad00[0x14];
    char *text;
} TextBox;

typedef struct Blend Blend;
typedef struct GadgetRecord GadgetRecord;

typedef struct { char pad[0x3C]; int language; } Settings;
extern Settings *D_0015332C;
extern int D_0015E1D8;
extern int D_0015E1DC;
extern int D_0015E1E0;
extern int D_0015E1E4;
extern unsigned char D_0015E1EC;
extern Blend D_0015E1F8;
extern Blend D_0015E220;
extern int D_0015E248[2][4];
extern int D_00186E38;
extern TextBox D_0027EAF0;

extern int func_09CC68(unsigned int index, int enable);
extern void func_09D0B8(int list, unsigned int color, float angle);
extern unsigned int func_0A1138(const Blend *blend);
extern void func_0972A0(unsigned int color);
extern void func_09DA10(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern void func_0972B0(unsigned int color);
extern int func_09CD18(unsigned int id, Rect *out, float value);
extern int func_096C90(Rect *rect);
extern char *func_109980(int key);
extern void func_098DA0(short x, short y, char *text);
extern void func_099708(short x, short y, char *text, float scale_x, float scale_y);
extern void func_098168(short x, short y, char *text, float scale_x, float scale_y);
extern void func_099058(short x, short y, char *text, float scale_x, float scale_y);
extern int func_01FD00(int slot, int offset);
extern int func_01FD28(int slot, int offset);
extern GadgetRecord *func_01F400(unsigned int slot, int offset);
extern int func_01F460(int slot, int offset);
extern ItemInfo *func_01F4A8(unsigned int slot, int offset);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_1097D0(char *text, unsigned int count);
extern void func_097ED0(short x, short y, char *text);
extern void func_099B10(TextBox *box);
extern void func_09BB60(int icon, Rect *rect, unsigned int color);
extern void func_0AF400(void);

static __inline__ int GetRowSprite(int row)
{
    return row * 4 + 0x3E8;
}

static __inline__ int GetRowLayout(int row)
{
    return row * 4 + 0x1D8;
}

static __inline__ void DrawSprite(int id, int align, unsigned int color)
{
    func_09DA10(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_0AFF58(void)
{
    Rect line;
    float scale;
    char text[0x100];
    Rect status;
    int cursor;
    int target;
    int item;
    unsigned int page;
    unsigned int i;

    cursor = D_0015E1DC != 0 ? D_0015E1D8 + 0x3E3 : D_0015E1D8 + 0x3DF;
    target = D_0015E1E0 + GetRowSprite(D_0015E1E4);
    item = D_0015E248[D_0015E1DC][D_0015E1D8];
    func_09CC68(0x3DC, D_0015E1EC);
    for (i = 0; i < 4; i++) {
        func_09CC68(i + 0x3DF, D_0015E1EC ^ 1);
        func_09CC68(i + 0x3E3, D_0015E1EC ^ 1);
    }
    func_09CC68(cursor, 0);
    if (D_0015E1EC != 0)
        func_09CC68(0x53C, 0);
    func_09D0B8(0x31, 0xFFFFFFFF, 0.0f);
    func_09CC68(0x53C, 1);
    func_09CC68(cursor, 1);
    if (D_0015E1EC == 0) {
        func_0972A0(func_0A1138(&D_0015E1F8));
        DrawSprite(cursor, 4, 0xFFFFFFFF);
    }
    func_0972B0(0xFFFFFFFF);
    func_09CD18(0x1E6, &line, 0.0f);
    func_098DA0(func_096C90(&line), line.bottom, func_109980(0x15F1));
    scale = 1.0f;
    switch (D_0015332C->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_09CD18(0x1E5, &line, 0.0f);
    func_099708(line.right, line.bottom, func_109980(0x15FB), scale, scale);
    func_09CD18(0x1E4, &line, 0.0f);
    func_098168(line.left, line.bottom, func_109980(0x15F8), scale, scale);
    if (item == 0 || !func_01FD00(item, -1) || func_01FD28(item, -1))
        func_0972B0(0xFF808080);
    func_09CD18(0x1E2, &line, 0.0f);
    func_099058(func_096C90(&line), line.bottom, func_109980(0x15F9), scale, scale);
    func_0972B0(0xFFFFFFFF);
    if (item == 0 || !func_01FD00(item, -1) || func_01FD28(item, -1) || func_01F400(item, -1))
        func_0972B0(0xFF808080);
    func_09CD18(0x1E3, &line, 0.0f);
    func_098168(line.left, line.bottom, func_109980(0x15F7), scale, scale);
    func_0972B0(0xFFFFFFFF);
    if (item != 0 && func_01FD00(item, -1) && !func_01FD28(item, -1)) {
        int record = func_01F460(item, D_00186E38);
        ItemInfo *info = func_01F4A8(item, -1);
        int key;

        if (record != 0 && info != 0) {
            func_09CD18(0x1E8, &line, 0.0f);
            strncpy(text, func_109980(info->name), sizeof(text));
            func_1097D0(text, 0x40);
            func_097ED0(line.left, line.bottom, text);
            if (D_0015E1EC != 0) {
                D_0027EAF0.text = func_109980(info->description);
                func_099B10(&D_0027EAF0);
            }
        }
        func_0A1138(&D_0015E220);
        func_09CD18(0x1E0, &status, 0.0f);
        key = func_01F400(item, -1) ? 0x1735 : 0x1734;
        func_098DA0(func_096C90(&status), status.bottom, func_109980(key));
    }
    if (D_0015E1EC == 0) {
        for (page = 0; page < 2; page++) {
            unsigned int column;

            for (column = 0; column < 4; column++) {
                int slot = D_0015E248[page][column];

                if (slot != 0) {
                    ItemInfo *info = func_01F4A8(slot, -1);

                    if (info != 0 && func_01FD00(slot, -1) && !func_01FD28(slot, -1)) {
                        func_09CD18(column + GetRowLayout(page), &line, 0.0f);
                        func_09BB60(info->icon, &line, 0xFFFFFFFF);
                    }
                }
            }
        }
        if (D_0015E1E0 >= 0) {
            func_09CC68(target, 1);
            DrawSprite(target, 2, func_0A1138(&D_0015E220));
            func_09CC68(target, 0);
        }
    }
    func_0AF400();
}
