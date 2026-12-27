/* RAC5 role
 * Symbol: func_0C83B8
 * Name: DrawQuickSelectPage
 * Kind: inferred
 * Subsystem: Pause menu / Quick select
 * Confidence: medium
 * Behavior: Draws the menu page that assigns items to the two quick select
 *   groups of four slots. It switches the frame sprites, draws the sprite
 *   under the cursor, writes the button captions, which are grey when the item
 *   under the cursor cannot be used, then shows the name, the description or
 *   the status line of that item, the icons of all slots and the sprite of the
 *   target slot. It ends with the page's scene drawing in func_0C7860.
 * Evidence: D_00213E88 is a table of two groups of four item numbers read
 *   with the cursor values D_00213E1C and D_00213E18; func_024FD0 returns the
 *   item text record and func_025828 and func_025850 test the state of the
 *   item; func_138860 returns localized text. The meaning of the flag
 *   D_00213E2C (it disables the slots and shows the description) is only
 *   partly known.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0C90C8
 */

/* LEVEL_02.REL:0x0C90C8 */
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
extern Settings *D_00208C2C;
extern int D_00213E18;
extern int D_00213E1C;
extern int D_00213E20;
extern int D_00213E24;
extern unsigned char D_00213E2C;
extern Blend D_00213E38;
extern Blend D_00213E60;
extern int D_00213E88[2][4];
extern int D_0024C748;
extern TextBox D_00340430;

extern int func_0B4F68(unsigned int index, int enable);
extern void func_0B53B8(int list, unsigned int color, float angle);
extern unsigned int func_0B93C8(const Blend *blend);
extern void func_0AF5A0(unsigned int color);
extern void func_0B5D10(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern void func_0AF5B0(unsigned int color);
extern int func_0B5018(unsigned int id, Rect *out, float value);
extern int func_0AEF90(Rect *rect);
extern char *func_138860(int key);
extern void func_0B10A0(short x, short y, char *text);
extern void func_0B1A08(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0B0468(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0B1358(short x, short y, char *text, float scale_x, float scale_y);
extern int func_025828(int slot, int offset);
extern int func_025850(int slot, int offset);
extern GadgetRecord *func_024F28(unsigned int slot, int offset);
extern int func_024F88(int slot, int offset);
extern ItemInfo *func_024FD0(unsigned int slot, int offset);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_1386B0(char *text, unsigned int count);
extern void func_0B01D0(short x, short y, char *text);
extern void func_0B1E10(TextBox *box);
extern void func_0B3E60(int icon, Rect *rect, unsigned int color);
extern void func_0C7860(void);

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
    func_0B5D10(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_0C83B8(void)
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

    cursor = D_00213E1C != 0 ? D_00213E18 + 0x3E3 : D_00213E18 + 0x3DF;
    target = D_00213E20 + GetRowSprite(D_00213E24);
    item = D_00213E88[D_00213E1C][D_00213E18];
    func_0B4F68(0x3DC, D_00213E2C);
    for (i = 0; i < 4; i++) {
        func_0B4F68(i + 0x3DF, D_00213E2C ^ 1);
        func_0B4F68(i + 0x3E3, D_00213E2C ^ 1);
    }
    func_0B4F68(cursor, 0);
    if (D_00213E2C != 0)
        func_0B4F68(0x53C, 0);
    func_0B53B8(0x31, 0xFFFFFFFF, 0.0f);
    func_0B4F68(0x53C, 1);
    func_0B4F68(cursor, 1);
    if (D_00213E2C == 0) {
        func_0AF5A0(func_0B93C8(&D_00213E38));
        DrawSprite(cursor, 4, 0xFFFFFFFF);
    }
    func_0AF5B0(0xFFFFFFFF);
    func_0B5018(0x1E6, &line, 0.0f);
    func_0B10A0(func_0AEF90(&line), line.bottom, func_138860(0x15F1));
    scale = 1.0f;
    switch (D_00208C2C->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_0B5018(0x1E5, &line, 0.0f);
    func_0B1A08(line.right, line.bottom, func_138860(0x15FB), scale, scale);
    func_0B5018(0x1E4, &line, 0.0f);
    func_0B0468(line.left, line.bottom, func_138860(0x15F8), scale, scale);
    if (item == 0 || !func_025828(item, -1) || func_025850(item, -1))
        func_0AF5B0(0xFF808080);
    func_0B5018(0x1E2, &line, 0.0f);
    func_0B1358(func_0AEF90(&line), line.bottom, func_138860(0x15F9), scale, scale);
    func_0AF5B0(0xFFFFFFFF);
    if (item == 0 || !func_025828(item, -1) || func_025850(item, -1) || func_024F28(item, -1))
        func_0AF5B0(0xFF808080);
    func_0B5018(0x1E3, &line, 0.0f);
    func_0B0468(line.left, line.bottom, func_138860(0x15F7), scale, scale);
    func_0AF5B0(0xFFFFFFFF);
    if (item != 0 && func_025828(item, -1) && !func_025850(item, -1)) {
        int record = func_024F88(item, D_0024C748);
        ItemInfo *info = func_024FD0(item, -1);
        int key;

        if (record != 0 && info != 0) {
            func_0B5018(0x1E8, &line, 0.0f);
            strncpy(text, func_138860(info->name), sizeof(text));
            func_1386B0(text, 0x40);
            func_0B01D0(line.left, line.bottom, text);
            if (D_00213E2C != 0) {
                D_00340430.text = func_138860(info->description);
                func_0B1E10(&D_00340430);
            }
        }
        func_0B93C8(&D_00213E60);
        func_0B5018(0x1E0, &status, 0.0f);
        key = func_024F28(item, -1) ? 0x1735 : 0x1734;
        func_0B10A0(func_0AEF90(&status), status.bottom, func_138860(key));
    }
    if (D_00213E2C == 0) {
        for (page = 0; page < 2; page++) {
            unsigned int column;

            for (column = 0; column < 4; column++) {
                int slot = D_00213E88[page][column];

                if (slot != 0) {
                    ItemInfo *info = func_024FD0(slot, -1);

                    if (info != 0 && func_025828(slot, -1) && !func_025850(slot, -1)) {
                        func_0B5018(column + GetRowLayout(page), &line, 0.0f);
                        func_0B3E60(info->icon, &line, 0xFFFFFFFF);
                    }
                }
            }
        }
        if (D_00213E20 >= 0) {
            func_0B4F68(target, 1);
            DrawSprite(target, 2, func_0B93C8(&D_00213E60));
            func_0B4F68(target, 0);
        }
    }
    func_0C7860();
}
