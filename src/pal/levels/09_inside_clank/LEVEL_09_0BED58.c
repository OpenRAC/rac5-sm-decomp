/* RAC5 role
 * Symbol: func_0BED58
 * Name: DrawQuickSelectPage
 * Kind: inferred
 * Subsystem: Pause menu / Quick select
 * Confidence: medium
 * Behavior: Draws the menu page that assigns items to the two quick select
 *   groups of four slots. It switches the frame sprites, draws the sprite
 *   under the cursor, writes the button captions, which are grey when the item
 *   under the cursor cannot be used, then shows the name, the description or
 *   the status line of that item, the icons of all slots and the sprite of the
 *   target slot. It ends with the page's scene drawing in func_0BE200.
 * Evidence: D_001E8CC8 is a table of two groups of four item numbers read
 *   with the cursor values D_001E8C5C and D_001E8C58; func_023968 returns the
 *   item text record and func_0241C0 and func_0241E8 test the state of the
 *   item; func_12B448 returns localized text. The meaning of the flag
 *   D_001E8C6C (it disables the slots and shows the description) is only
 *   partly known.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0BFA68
 */

/* LEVEL_09.REL:0x0BFA68 */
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
extern Settings *D_001DDDAC;
extern int D_001E8C58;
extern int D_001E8C5C;
extern int D_001E8C60;
extern int D_001E8C64;
extern unsigned char D_001E8C6C;
extern Blend D_001E8C78;
extern Blend D_001E8CA0;
extern int D_001E8CC8[2][4];
extern int D_0021C9B8;
extern TextBox D_003106B0;

extern int func_0AB908(unsigned int index, int enable);
extern void func_0ABD58(int list, unsigned int color, float angle);
extern unsigned int func_0AFD68(const Blend *blend);
extern void func_0A5F40(unsigned int color);
extern void func_0AC6B0(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern void func_0A5F50(unsigned int color);
extern int func_0AB9B8(unsigned int id, Rect *out, float value);
extern int func_0A5930(Rect *rect);
extern char *func_12B448(int key);
extern void func_0A7A40(short x, short y, char *text);
extern void func_0A83A8(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0A6E08(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0A7CF8(short x, short y, char *text, float scale_x, float scale_y);
extern int func_0241C0(int slot, int offset);
extern int func_0241E8(int slot, int offset);
extern GadgetRecord *func_0238C0(unsigned int slot, int offset);
extern int func_023920(int slot, int offset);
extern ItemInfo *func_023968(unsigned int slot, int offset);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_12B298(char *text, unsigned int count);
extern void func_0A6B70(short x, short y, char *text);
extern void func_0A87B0(TextBox *box);
extern void func_0AA800(int icon, Rect *rect, unsigned int color);
extern void func_0BE200(void);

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
    func_0AC6B0(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_0BED58(void)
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

    cursor = D_001E8C5C != 0 ? D_001E8C58 + 0x3E3 : D_001E8C58 + 0x3DF;
    target = D_001E8C60 + GetRowSprite(D_001E8C64);
    item = D_001E8CC8[D_001E8C5C][D_001E8C58];
    func_0AB908(0x3DC, D_001E8C6C);
    for (i = 0; i < 4; i++) {
        func_0AB908(i + 0x3DF, D_001E8C6C ^ 1);
        func_0AB908(i + 0x3E3, D_001E8C6C ^ 1);
    }
    func_0AB908(cursor, 0);
    if (D_001E8C6C != 0)
        func_0AB908(0x53C, 0);
    func_0ABD58(0x31, 0xFFFFFFFF, 0.0f);
    func_0AB908(0x53C, 1);
    func_0AB908(cursor, 1);
    if (D_001E8C6C == 0) {
        func_0A5F40(func_0AFD68(&D_001E8C78));
        DrawSprite(cursor, 4, 0xFFFFFFFF);
    }
    func_0A5F50(0xFFFFFFFF);
    func_0AB9B8(0x1E6, &line, 0.0f);
    func_0A7A40(func_0A5930(&line), line.bottom, func_12B448(0x15F1));
    scale = 1.0f;
    switch (D_001DDDAC->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_0AB9B8(0x1E5, &line, 0.0f);
    func_0A83A8(line.right, line.bottom, func_12B448(0x15FB), scale, scale);
    func_0AB9B8(0x1E4, &line, 0.0f);
    func_0A6E08(line.left, line.bottom, func_12B448(0x15F8), scale, scale);
    if (item == 0 || !func_0241C0(item, -1) || func_0241E8(item, -1))
        func_0A5F50(0xFF808080);
    func_0AB9B8(0x1E2, &line, 0.0f);
    func_0A7CF8(func_0A5930(&line), line.bottom, func_12B448(0x15F9), scale, scale);
    func_0A5F50(0xFFFFFFFF);
    if (item == 0 || !func_0241C0(item, -1) || func_0241E8(item, -1) || func_0238C0(item, -1))
        func_0A5F50(0xFF808080);
    func_0AB9B8(0x1E3, &line, 0.0f);
    func_0A6E08(line.left, line.bottom, func_12B448(0x15F7), scale, scale);
    func_0A5F50(0xFFFFFFFF);
    if (item != 0 && func_0241C0(item, -1) && !func_0241E8(item, -1)) {
        int record = func_023920(item, D_0021C9B8);
        ItemInfo *info = func_023968(item, -1);
        int key;

        if (record != 0 && info != 0) {
            func_0AB9B8(0x1E8, &line, 0.0f);
            strncpy(text, func_12B448(info->name), sizeof(text));
            func_12B298(text, 0x40);
            func_0A6B70(line.left, line.bottom, text);
            if (D_001E8C6C != 0) {
                D_003106B0.text = func_12B448(info->description);
                func_0A87B0(&D_003106B0);
            }
        }
        func_0AFD68(&D_001E8CA0);
        func_0AB9B8(0x1E0, &status, 0.0f);
        key = func_0238C0(item, -1) ? 0x1735 : 0x1734;
        func_0A7A40(func_0A5930(&status), status.bottom, func_12B448(key));
    }
    if (D_001E8C6C == 0) {
        for (page = 0; page < 2; page++) {
            unsigned int column;

            for (column = 0; column < 4; column++) {
                int slot = D_001E8CC8[page][column];

                if (slot != 0) {
                    ItemInfo *info = func_023968(slot, -1);

                    if (info != 0 && func_0241C0(slot, -1) && !func_0241E8(slot, -1)) {
                        func_0AB9B8(column + GetRowLayout(page), &line, 0.0f);
                        func_0AA800(info->icon, &line, 0xFFFFFFFF);
                    }
                }
            }
        }
        if (D_001E8C60 >= 0) {
            func_0AB908(target, 1);
            DrawSprite(target, 2, func_0AFD68(&D_001E8CA0));
            func_0AB908(target, 0);
        }
    }
    func_0BE200();
}
