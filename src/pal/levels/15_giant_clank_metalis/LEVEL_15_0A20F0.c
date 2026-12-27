/* RAC5 role
 * Symbol: func_0A20F0
 * Name: DrawQuickSelectPage
 * Kind: inferred
 * Subsystem: Pause menu / Quick select
 * Confidence: medium
 * Behavior: Draws the menu page that assigns items to the two quick select
 *   groups of four slots. It switches the frame sprites, draws the sprite
 *   under the cursor, writes the button captions, which are grey when the item
 *   under the cursor cannot be used, then shows the name, the description or
 *   the status line of that item, the icons of all slots and the sprite of the
 *   target slot. It ends with the page's scene drawing in func_0A1598.
 * Evidence: D_00153B48 is a table of two groups of four item numbers read
 *   with the cursor values D_00153ADC and D_00153AD8; func_01E9D8 returns the
 *   item text record and func_01F230 and func_01F258 test the state of the
 *   item; func_0F1378 returns localized text. The meaning of the flag
 *   D_00153AEC (it disables the slots and shows the description) is only
 *   partly known.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0A2D50, LEVEL_21.REL + 0x0A2D50
 */

/* LEVEL_15.REL:0x0A2D50 */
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
extern Settings *D_00148C2C;
extern int D_00153AD8;
extern int D_00153ADC;
extern int D_00153AE0;
extern int D_00153AE4;
extern unsigned char D_00153AEC;
extern Blend D_00153AF8;
extern Blend D_00153B20;
extern int D_00153B48[2][4];
extern int D_0017D3B8;
extern TextBox D_00240770;

extern int func_08EF20(unsigned int index, int enable);
extern void func_08F370(int list, unsigned int color, float angle);
extern unsigned int func_093380(const Blend *blend);
extern void func_089558(unsigned int color);
extern void func_08FCC8(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern void func_089568(unsigned int color);
extern int func_08EFD0(unsigned int id, Rect *out, float value);
extern int func_088F48(Rect *rect);
extern char *func_0F1378(int key);
extern void func_08B058(short x, short y, char *text);
extern void func_08B9C0(short x, short y, char *text, float scale_x, float scale_y);
extern void func_08A420(short x, short y, char *text, float scale_x, float scale_y);
extern void func_08B310(short x, short y, char *text, float scale_x, float scale_y);
extern int func_01F230(int slot, int offset);
extern int func_01F258(int slot, int offset);
extern GadgetRecord *func_01E930(unsigned int slot, int offset);
extern int func_01E990(int slot, int offset);
extern ItemInfo *func_01E9D8(unsigned int slot, int offset);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0F11C8(char *text, unsigned int count);
extern void func_08A188(short x, short y, char *text);
extern void func_08BDC8(TextBox *box);
extern void func_08DE18(int icon, Rect *rect, unsigned int color);
extern void func_0A1598(void);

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
    func_08FCC8(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_0A20F0(void)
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

    cursor = D_00153ADC != 0 ? D_00153AD8 + 0x3E3 : D_00153AD8 + 0x3DF;
    target = D_00153AE0 + GetRowSprite(D_00153AE4);
    item = D_00153B48[D_00153ADC][D_00153AD8];
    func_08EF20(0x3DC, D_00153AEC);
    for (i = 0; i < 4; i++) {
        func_08EF20(i + 0x3DF, D_00153AEC ^ 1);
        func_08EF20(i + 0x3E3, D_00153AEC ^ 1);
    }
    func_08EF20(cursor, 0);
    if (D_00153AEC != 0)
        func_08EF20(0x53C, 0);
    func_08F370(0x31, 0xFFFFFFFF, 0.0f);
    func_08EF20(0x53C, 1);
    func_08EF20(cursor, 1);
    if (D_00153AEC == 0) {
        func_089558(func_093380(&D_00153AF8));
        DrawSprite(cursor, 4, 0xFFFFFFFF);
    }
    func_089568(0xFFFFFFFF);
    func_08EFD0(0x1E6, &line, 0.0f);
    func_08B058(func_088F48(&line), line.bottom, func_0F1378(0x15F1));
    scale = 1.0f;
    switch (D_00148C2C->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_08EFD0(0x1E5, &line, 0.0f);
    func_08B9C0(line.right, line.bottom, func_0F1378(0x15FB), scale, scale);
    func_08EFD0(0x1E4, &line, 0.0f);
    func_08A420(line.left, line.bottom, func_0F1378(0x15F8), scale, scale);
    if (item == 0 || !func_01F230(item, -1) || func_01F258(item, -1))
        func_089568(0xFF808080);
    func_08EFD0(0x1E2, &line, 0.0f);
    func_08B310(func_088F48(&line), line.bottom, func_0F1378(0x15F9), scale, scale);
    func_089568(0xFFFFFFFF);
    if (item == 0 || !func_01F230(item, -1) || func_01F258(item, -1) || func_01E930(item, -1))
        func_089568(0xFF808080);
    func_08EFD0(0x1E3, &line, 0.0f);
    func_08A420(line.left, line.bottom, func_0F1378(0x15F7), scale, scale);
    func_089568(0xFFFFFFFF);
    if (item != 0 && func_01F230(item, -1) && !func_01F258(item, -1)) {
        int record = func_01E990(item, D_0017D3B8);
        ItemInfo *info = func_01E9D8(item, -1);
        int key;

        if (record != 0 && info != 0) {
            func_08EFD0(0x1E8, &line, 0.0f);
            strncpy(text, func_0F1378(info->name), sizeof(text));
            func_0F11C8(text, 0x40);
            func_08A188(line.left, line.bottom, text);
            if (D_00153AEC != 0) {
                D_00240770.text = func_0F1378(info->description);
                func_08BDC8(&D_00240770);
            }
        }
        func_093380(&D_00153B20);
        func_08EFD0(0x1E0, &status, 0.0f);
        key = func_01E930(item, -1) ? 0x1735 : 0x1734;
        func_08B058(func_088F48(&status), status.bottom, func_0F1378(key));
    }
    if (D_00153AEC == 0) {
        for (page = 0; page < 2; page++) {
            unsigned int column;

            for (column = 0; column < 4; column++) {
                int slot = D_00153B48[page][column];

                if (slot != 0) {
                    ItemInfo *info = func_01E9D8(slot, -1);

                    if (info != 0 && func_01F230(slot, -1) && !func_01F258(slot, -1)) {
                        func_08EFD0(column + GetRowLayout(page), &line, 0.0f);
                        func_08DE18(info->icon, &line, 0xFFFFFFFF);
                    }
                }
            }
        }
        if (D_00153AE0 >= 0) {
            func_08EF20(target, 1);
            DrawSprite(target, 2, func_093380(&D_00153B20));
            func_08EF20(target, 0);
        }
    }
    func_0A1598();
}
