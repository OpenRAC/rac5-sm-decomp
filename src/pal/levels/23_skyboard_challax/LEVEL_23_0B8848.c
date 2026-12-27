/* RAC5 role
 * Symbol: func_0B8848
 * Name: DrawQuickSelectPage
 * Kind: inferred
 * Subsystem: Pause menu / Quick select
 * Confidence: medium
 * Behavior: Draws the menu page that assigns items to the two quick select
 *   groups of four slots. It switches the frame sprites, draws the sprite
 *   under the cursor, writes the button captions, which are grey when the item
 *   under the cursor cannot be used, then shows the name, the description or
 *   the status line of that item, the icons of all slots and the sprite of the
 *   target slot. It ends with the page's scene drawing in func_0B7CF0.
 * Evidence: D_001D22C8 is a table of two groups of four item numbers read
 *   with the cursor values D_001D225C and D_001D2258; func_022710 returns the
 *   item text record and func_022F68 and func_022F90 test the state of the
 *   item; func_123C28 returns localized text. The meaning of the flag
 *   D_001D226C (it disables the slots and shows the description) is only
 *   partly known.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0B94E8
 */

/* LEVEL_23.REL:0x0B94E8 */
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
extern Settings *D_001C73AC;
extern int D_001D2258;
extern int D_001D225C;
extern int D_001D2260;
extern int D_001D2264;
extern unsigned char D_001D226C;
extern Blend D_001D2278;
extern Blend D_001D22A0;
extern int D_001D22C8[2][4];
extern int D_002026B8;
extern TextBox D_002FA370;

extern int func_0A53C8(unsigned int index, int enable);
extern void func_0A5818(int list, unsigned int color, float angle);
extern unsigned int func_0A9898(const Blend *blend);
extern void func_09FA00(unsigned int color);
extern void func_0A6170(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern void func_09FA10(unsigned int color);
extern int func_0A5478(unsigned int id, Rect *out, float value);
extern int func_09F3F0(Rect *rect);
extern char *func_123C28(int key);
extern void func_0A1500(short x, short y, char *text);
extern void func_0A1E68(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0A08C8(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0A17B8(short x, short y, char *text, float scale_x, float scale_y);
extern int func_022F68(int slot, int offset);
extern int func_022F90(int slot, int offset);
extern GadgetRecord *func_022668(unsigned int slot, int offset);
extern int func_0226C8(int slot, int offset);
extern ItemInfo *func_022710(unsigned int slot, int offset);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_123A78(char *text, unsigned int count);
extern void func_0A0630(short x, short y, char *text);
extern void func_0A2270(TextBox *box);
extern void func_0A42C0(int icon, Rect *rect, unsigned int color);
extern void func_0B7CF0(void);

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
    func_0A6170(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_0B8848(void)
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

    cursor = D_001D225C != 0 ? D_001D2258 + 0x3E3 : D_001D2258 + 0x3DF;
    target = D_001D2260 + GetRowSprite(D_001D2264);
    item = D_001D22C8[D_001D225C][D_001D2258];
    func_0A53C8(0x3DC, D_001D226C);
    for (i = 0; i < 4; i++) {
        func_0A53C8(i + 0x3DF, D_001D226C ^ 1);
        func_0A53C8(i + 0x3E3, D_001D226C ^ 1);
    }
    func_0A53C8(cursor, 0);
    if (D_001D226C != 0)
        func_0A53C8(0x53C, 0);
    func_0A5818(0x31, 0xFFFFFFFF, 0.0f);
    func_0A53C8(0x53C, 1);
    func_0A53C8(cursor, 1);
    if (D_001D226C == 0) {
        func_09FA00(func_0A9898(&D_001D2278));
        DrawSprite(cursor, 4, 0xFFFFFFFF);
    }
    func_09FA10(0xFFFFFFFF);
    func_0A5478(0x1E6, &line, 0.0f);
    func_0A1500(func_09F3F0(&line), line.bottom, func_123C28(0x15F1));
    scale = 1.0f;
    switch (D_001C73AC->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_0A5478(0x1E5, &line, 0.0f);
    func_0A1E68(line.right, line.bottom, func_123C28(0x15FB), scale, scale);
    func_0A5478(0x1E4, &line, 0.0f);
    func_0A08C8(line.left, line.bottom, func_123C28(0x15F8), scale, scale);
    if (item == 0 || !func_022F68(item, -1) || func_022F90(item, -1))
        func_09FA10(0xFF808080);
    func_0A5478(0x1E2, &line, 0.0f);
    func_0A17B8(func_09F3F0(&line), line.bottom, func_123C28(0x15F9), scale, scale);
    func_09FA10(0xFFFFFFFF);
    if (item == 0 || !func_022F68(item, -1) || func_022F90(item, -1) || func_022668(item, -1))
        func_09FA10(0xFF808080);
    func_0A5478(0x1E3, &line, 0.0f);
    func_0A08C8(line.left, line.bottom, func_123C28(0x15F7), scale, scale);
    func_09FA10(0xFFFFFFFF);
    if (item != 0 && func_022F68(item, -1) && !func_022F90(item, -1)) {
        int record = func_0226C8(item, D_002026B8);
        ItemInfo *info = func_022710(item, -1);
        int key;

        if (record != 0 && info != 0) {
            func_0A5478(0x1E8, &line, 0.0f);
            strncpy(text, func_123C28(info->name), sizeof(text));
            func_123A78(text, 0x40);
            func_0A0630(line.left, line.bottom, text);
            if (D_001D226C != 0) {
                D_002FA370.text = func_123C28(info->description);
                func_0A2270(&D_002FA370);
            }
        }
        func_0A9898(&D_001D22A0);
        func_0A5478(0x1E0, &status, 0.0f);
        key = func_022668(item, -1) ? 0x1735 : 0x1734;
        func_0A1500(func_09F3F0(&status), status.bottom, func_123C28(key));
    }
    if (D_001D226C == 0) {
        for (page = 0; page < 2; page++) {
            unsigned int column;

            for (column = 0; column < 4; column++) {
                int slot = D_001D22C8[page][column];

                if (slot != 0) {
                    ItemInfo *info = func_022710(slot, -1);

                    if (info != 0 && func_022F68(slot, -1) && !func_022F90(slot, -1)) {
                        func_0A5478(column + GetRowLayout(page), &line, 0.0f);
                        func_0A42C0(info->icon, &line, 0xFFFFFFFF);
                    }
                }
            }
        }
        if (D_001D2260 >= 0) {
            func_0A53C8(target, 1);
            DrawSprite(target, 2, func_0A9898(&D_001D22A0));
            func_0A53C8(target, 0);
        }
    }
    func_0B7CF0();
}
