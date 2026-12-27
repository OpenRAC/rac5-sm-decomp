/* RAC5 role
 * Symbol: func_0C0050
 * Name: DrawQuickSelectPage
 * Kind: inferred
 * Subsystem: Pause menu / Quick select
 * Confidence: medium
 * Behavior: Draws the menu page that assigns items to the two quick select
 *   groups of four slots. It switches the frame sprites, draws the sprite
 *   under the cursor, writes the button captions, which are grey when the item
 *   under the cursor cannot be used, then shows the name, the description or
 *   the status line of that item, the icons of all slots and the sprite of the
 *   target slot. It ends with the page's scene drawing in func_0BF4F8.
 * Evidence: D_001EE248 is a table of two groups of four item numbers read
 *   with the cursor values D_001EE1DC and D_001EE1D8; func_023608 returns the
 *   item text record and func_023E60 and func_023E88 test the state of the
 *   item; func_12DE28 returns localized text. The meaning of the flag
 *   D_001EE1EC (it disables the slots and shows the description) is only
 *   partly known.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C0D50
 */

/* LEVEL_05.REL:0x0C0D50 */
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
extern Settings *D_001E332C;
extern int D_001EE1D8;
extern int D_001EE1DC;
extern int D_001EE1E0;
extern int D_001EE1E4;
extern unsigned char D_001EE1EC;
extern Blend D_001EE1F8;
extern Blend D_001EE220;
extern int D_001EE248[2][4];
extern int D_00220F38;
extern TextBox D_00314DF0;

extern int func_0ACC18(unsigned int index, int enable);
extern void func_0AD068(int list, unsigned int color, float angle);
extern unsigned int func_0B1078(const Blend *blend);
extern void func_0A7250(unsigned int color);
extern void func_0AD9C0(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern void func_0A7260(unsigned int color);
extern int func_0ACCC8(unsigned int id, Rect *out, float value);
extern int func_0A6C40(Rect *rect);
extern char *func_12DE28(int key);
extern void func_0A8D50(short x, short y, char *text);
extern void func_0A96B8(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0A8118(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0A9008(short x, short y, char *text, float scale_x, float scale_y);
extern int func_023E60(int slot, int offset);
extern int func_023E88(int slot, int offset);
extern GadgetRecord *func_023560(unsigned int slot, int offset);
extern int func_0235C0(int slot, int offset);
extern ItemInfo *func_023608(unsigned int slot, int offset);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_12DC78(char *text, unsigned int count);
extern void func_0A7E80(short x, short y, char *text);
extern void func_0A9AC0(TextBox *box);
extern void func_0ABB10(int icon, Rect *rect, unsigned int color);
extern void func_0BF4F8(void);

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
    func_0AD9C0(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_0C0050(void)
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

    cursor = D_001EE1DC != 0 ? D_001EE1D8 + 0x3E3 : D_001EE1D8 + 0x3DF;
    target = D_001EE1E0 + GetRowSprite(D_001EE1E4);
    item = D_001EE248[D_001EE1DC][D_001EE1D8];
    func_0ACC18(0x3DC, D_001EE1EC);
    for (i = 0; i < 4; i++) {
        func_0ACC18(i + 0x3DF, D_001EE1EC ^ 1);
        func_0ACC18(i + 0x3E3, D_001EE1EC ^ 1);
    }
    func_0ACC18(cursor, 0);
    if (D_001EE1EC != 0)
        func_0ACC18(0x53C, 0);
    func_0AD068(0x31, 0xFFFFFFFF, 0.0f);
    func_0ACC18(0x53C, 1);
    func_0ACC18(cursor, 1);
    if (D_001EE1EC == 0) {
        func_0A7250(func_0B1078(&D_001EE1F8));
        DrawSprite(cursor, 4, 0xFFFFFFFF);
    }
    func_0A7260(0xFFFFFFFF);
    func_0ACCC8(0x1E6, &line, 0.0f);
    func_0A8D50(func_0A6C40(&line), line.bottom, func_12DE28(0x15F1));
    scale = 1.0f;
    switch (D_001E332C->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_0ACCC8(0x1E5, &line, 0.0f);
    func_0A96B8(line.right, line.bottom, func_12DE28(0x15FB), scale, scale);
    func_0ACCC8(0x1E4, &line, 0.0f);
    func_0A8118(line.left, line.bottom, func_12DE28(0x15F8), scale, scale);
    if (item == 0 || !func_023E60(item, -1) || func_023E88(item, -1))
        func_0A7260(0xFF808080);
    func_0ACCC8(0x1E2, &line, 0.0f);
    func_0A9008(func_0A6C40(&line), line.bottom, func_12DE28(0x15F9), scale, scale);
    func_0A7260(0xFFFFFFFF);
    if (item == 0 || !func_023E60(item, -1) || func_023E88(item, -1) || func_023560(item, -1))
        func_0A7260(0xFF808080);
    func_0ACCC8(0x1E3, &line, 0.0f);
    func_0A8118(line.left, line.bottom, func_12DE28(0x15F7), scale, scale);
    func_0A7260(0xFFFFFFFF);
    if (item != 0 && func_023E60(item, -1) && !func_023E88(item, -1)) {
        int record = func_0235C0(item, D_00220F38);
        ItemInfo *info = func_023608(item, -1);
        int key;

        if (record != 0 && info != 0) {
            func_0ACCC8(0x1E8, &line, 0.0f);
            strncpy(text, func_12DE28(info->name), sizeof(text));
            func_12DC78(text, 0x40);
            func_0A7E80(line.left, line.bottom, text);
            if (D_001EE1EC != 0) {
                D_00314DF0.text = func_12DE28(info->description);
                func_0A9AC0(&D_00314DF0);
            }
        }
        func_0B1078(&D_001EE220);
        func_0ACCC8(0x1E0, &status, 0.0f);
        key = func_023560(item, -1) ? 0x1735 : 0x1734;
        func_0A8D50(func_0A6C40(&status), status.bottom, func_12DE28(key));
    }
    if (D_001EE1EC == 0) {
        for (page = 0; page < 2; page++) {
            unsigned int column;

            for (column = 0; column < 4; column++) {
                int slot = D_001EE248[page][column];

                if (slot != 0) {
                    ItemInfo *info = func_023608(slot, -1);

                    if (info != 0 && func_023E60(slot, -1) && !func_023E88(slot, -1)) {
                        func_0ACCC8(column + GetRowLayout(page), &line, 0.0f);
                        func_0ABB10(info->icon, &line, 0xFFFFFFFF);
                    }
                }
            }
        }
        if (D_001EE1E0 >= 0) {
            func_0ACC18(target, 1);
            DrawSprite(target, 2, func_0B1078(&D_001EE220));
            func_0ACC18(target, 0);
        }
    }
    func_0BF4F8();
}
