/* RAC5 role
 * Symbol: func_0BB370
 * Name: DrawQuickSelectPage
 * Kind: inferred
 * Subsystem: Pause menu / Quick select
 * Confidence: medium
 * Behavior: Draws the menu page that assigns items to the two quick select
 *   groups of four slots. It switches the frame sprites, draws the sprite
 *   under the cursor, writes the button captions, which are grey when the item
 *   under the cursor cannot be used, then shows the name, the description or
 *   the status line of that item, the icons of all slots and the sprite of the
 *   target slot. It ends with the page's scene drawing in func_0BA818.
 * Evidence: D_001CFB48 is a table of two groups of four item numbers read
 *   with the cursor values D_001CFADC and D_001CFAD8; func_022448 returns the
 *   item text record and func_022CA0 and func_022CC8 test the state of the
 *   item; func_127FB0 returns localized text. The meaning of the flag
 *   D_001CFAEC (it disables the slots and shows the description) is only
 *   partly known.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0BC020
 */

/* LEVEL_24.REL:0x0BC020 */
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
extern Settings *D_001C4C2C;
extern int D_001CFAD8;
extern int D_001CFADC;
extern int D_001CFAE0;
extern int D_001CFAE4;
extern unsigned char D_001CFAEC;
extern Blend D_001CFAF8;
extern Blend D_001CFB20;
extern int D_001CFB48[2][4];
extern int D_00201138;
extern TextBox D_002F4DF0;

extern int func_0A7ED0(unsigned int index, int enable);
extern void func_0A8320(int list, unsigned int color, float angle);
extern unsigned int func_0AC330(const Blend *blend);
extern void func_0A2508(unsigned int color);
extern void func_0A8C78(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern void func_0A2518(unsigned int color);
extern int func_0A7F80(unsigned int id, Rect *out, float value);
extern int func_0A1EF8(Rect *rect);
extern char *func_127FB0(int key);
extern void func_0A4008(short x, short y, char *text);
extern void func_0A4970(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0A33D0(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0A42C0(short x, short y, char *text, float scale_x, float scale_y);
extern int func_022CA0(int slot, int offset);
extern int func_022CC8(int slot, int offset);
extern GadgetRecord *func_0223A0(unsigned int slot, int offset);
extern int func_022400(int slot, int offset);
extern ItemInfo *func_022448(unsigned int slot, int offset);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_127E00(char *text, unsigned int count);
extern void func_0A3138(short x, short y, char *text);
extern void func_0A4D78(TextBox *box);
extern void func_0A6DC8(int icon, Rect *rect, unsigned int color);
extern void func_0BA818(void);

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
    func_0A8C78(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_0BB370(void)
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

    cursor = D_001CFADC != 0 ? D_001CFAD8 + 0x3E3 : D_001CFAD8 + 0x3DF;
    target = D_001CFAE0 + GetRowSprite(D_001CFAE4);
    item = D_001CFB48[D_001CFADC][D_001CFAD8];
    func_0A7ED0(0x3DC, D_001CFAEC);
    for (i = 0; i < 4; i++) {
        func_0A7ED0(i + 0x3DF, D_001CFAEC ^ 1);
        func_0A7ED0(i + 0x3E3, D_001CFAEC ^ 1);
    }
    func_0A7ED0(cursor, 0);
    if (D_001CFAEC != 0)
        func_0A7ED0(0x53C, 0);
    func_0A8320(0x31, 0xFFFFFFFF, 0.0f);
    func_0A7ED0(0x53C, 1);
    func_0A7ED0(cursor, 1);
    if (D_001CFAEC == 0) {
        func_0A2508(func_0AC330(&D_001CFAF8));
        DrawSprite(cursor, 4, 0xFFFFFFFF);
    }
    func_0A2518(0xFFFFFFFF);
    func_0A7F80(0x1E6, &line, 0.0f);
    func_0A4008(func_0A1EF8(&line), line.bottom, func_127FB0(0x15F1));
    scale = 1.0f;
    switch (D_001C4C2C->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_0A7F80(0x1E5, &line, 0.0f);
    func_0A4970(line.right, line.bottom, func_127FB0(0x15FB), scale, scale);
    func_0A7F80(0x1E4, &line, 0.0f);
    func_0A33D0(line.left, line.bottom, func_127FB0(0x15F8), scale, scale);
    if (item == 0 || !func_022CA0(item, -1) || func_022CC8(item, -1))
        func_0A2518(0xFF808080);
    func_0A7F80(0x1E2, &line, 0.0f);
    func_0A42C0(func_0A1EF8(&line), line.bottom, func_127FB0(0x15F9), scale, scale);
    func_0A2518(0xFFFFFFFF);
    if (item == 0 || !func_022CA0(item, -1) || func_022CC8(item, -1) || func_0223A0(item, -1))
        func_0A2518(0xFF808080);
    func_0A7F80(0x1E3, &line, 0.0f);
    func_0A33D0(line.left, line.bottom, func_127FB0(0x15F7), scale, scale);
    func_0A2518(0xFFFFFFFF);
    if (item != 0 && func_022CA0(item, -1) && !func_022CC8(item, -1)) {
        int record = func_022400(item, D_00201138);
        ItemInfo *info = func_022448(item, -1);
        int key;

        if (record != 0 && info != 0) {
            func_0A7F80(0x1E8, &line, 0.0f);
            strncpy(text, func_127FB0(info->name), sizeof(text));
            func_127E00(text, 0x40);
            func_0A3138(line.left, line.bottom, text);
            if (D_001CFAEC != 0) {
                D_002F4DF0.text = func_127FB0(info->description);
                func_0A4D78(&D_002F4DF0);
            }
        }
        func_0AC330(&D_001CFB20);
        func_0A7F80(0x1E0, &status, 0.0f);
        key = func_0223A0(item, -1) ? 0x1735 : 0x1734;
        func_0A4008(func_0A1EF8(&status), status.bottom, func_127FB0(key));
    }
    if (D_001CFAEC == 0) {
        for (page = 0; page < 2; page++) {
            unsigned int column;

            for (column = 0; column < 4; column++) {
                int slot = D_001CFB48[page][column];

                if (slot != 0) {
                    ItemInfo *info = func_022448(slot, -1);

                    if (info != 0 && func_022CA0(slot, -1) && !func_022CC8(slot, -1)) {
                        func_0A7F80(column + GetRowLayout(page), &line, 0.0f);
                        func_0A6DC8(info->icon, &line, 0xFFFFFFFF);
                    }
                }
            }
        }
        if (D_001CFAE0 >= 0) {
            func_0A7ED0(target, 1);
            DrawSprite(target, 2, func_0AC330(&D_001CFB20));
            func_0A7ED0(target, 0);
        }
    }
    func_0BA818();
}
