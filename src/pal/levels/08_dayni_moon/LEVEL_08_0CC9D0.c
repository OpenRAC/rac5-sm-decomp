/* RAC5 role
 * Symbol: func_0CC9D0
 * Name: DrawQuickSelectPage
 * Kind: inferred
 * Subsystem: Pause menu / Quick select
 * Confidence: medium
 * Behavior: Draws the menu page that assigns items to the two quick select
 *   groups of four slots. It switches the frame sprites, draws the sprite
 *   under the cursor, writes the button captions, which are grey when the item
 *   under the cursor cannot be used, then shows the name, the description or
 *   the status line of that item, the icons of all slots and the sprite of the
 *   target slot. It ends with the page's scene drawing in func_0CBE78.
 * Evidence: D_00247D88 is a table of two groups of four item numbers read
 *   with the cursor values D_00247D1C and D_00247D18; func_024EF0 returns the
 *   item text record and func_025748 and func_025770 test the state of the
 *   item; func_1439E8 returns localized text. The meaning of the flag
 *   D_00247D2C (it disables the slots and shows the description) is only
 *   partly known.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0CD6E0
 */

/* LEVEL_08.REL:0x0CD6E0 */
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
extern Settings *D_0023CB2C;
extern int D_00247D18;
extern int D_00247D1C;
extern int D_00247D20;
extern int D_00247D24;
extern unsigned char D_00247D2C;
extern Blend D_00247D38;
extern Blend D_00247D60;
extern int D_00247D88[2][4];
extern int D_002844C8;
extern TextBox D_003781B0;

extern int func_0B8F90(unsigned int index, int enable);
extern void func_0B93E0(int list, unsigned int color, float angle);
extern unsigned int func_0BD750(const Blend *blend);
extern void func_0B35C8(unsigned int color);
extern void func_0B9D38(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern void func_0B35D8(unsigned int color);
extern int func_0B9040(unsigned int id, Rect *out, float value);
extern int func_0B2F78(Rect *rect);
extern char *func_1439E8(int key);
extern void func_0B50C8(short x, short y, char *text);
extern void func_0B5A30(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0B4490(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0B5380(short x, short y, char *text, float scale_x, float scale_y);
extern int func_025748(int slot, int offset);
extern int func_025770(int slot, int offset);
extern GadgetRecord *func_024E48(unsigned int slot, int offset);
extern int func_024EA8(int slot, int offset);
extern ItemInfo *func_024EF0(unsigned int slot, int offset);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_143838(char *text, unsigned int count);
extern void func_0B41F8(short x, short y, char *text);
extern void func_0B5E38(TextBox *box);
extern void func_0B7E88(int icon, Rect *rect, unsigned int color);
extern void func_0CBE78(void);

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
    func_0B9D38(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_0CC9D0(void)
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

    cursor = D_00247D1C != 0 ? D_00247D18 + 0x3E3 : D_00247D18 + 0x3DF;
    target = D_00247D20 + GetRowSprite(D_00247D24);
    item = D_00247D88[D_00247D1C][D_00247D18];
    func_0B8F90(0x3DC, D_00247D2C);
    for (i = 0; i < 4; i++) {
        func_0B8F90(i + 0x3DF, D_00247D2C ^ 1);
        func_0B8F90(i + 0x3E3, D_00247D2C ^ 1);
    }
    func_0B8F90(cursor, 0);
    if (D_00247D2C != 0)
        func_0B8F90(0x53C, 0);
    func_0B93E0(0x31, 0xFFFFFFFF, 0.0f);
    func_0B8F90(0x53C, 1);
    func_0B8F90(cursor, 1);
    if (D_00247D2C == 0) {
        func_0B35C8(func_0BD750(&D_00247D38));
        DrawSprite(cursor, 4, 0xFFFFFFFF);
    }
    func_0B35D8(0xFFFFFFFF);
    func_0B9040(0x1E6, &line, 0.0f);
    func_0B50C8(func_0B2F78(&line), line.bottom, func_1439E8(0x15F1));
    scale = 1.0f;
    switch (D_0023CB2C->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_0B9040(0x1E5, &line, 0.0f);
    func_0B5A30(line.right, line.bottom, func_1439E8(0x15FB), scale, scale);
    func_0B9040(0x1E4, &line, 0.0f);
    func_0B4490(line.left, line.bottom, func_1439E8(0x15F8), scale, scale);
    if (item == 0 || !func_025748(item, -1) || func_025770(item, -1))
        func_0B35D8(0xFF808080);
    func_0B9040(0x1E2, &line, 0.0f);
    func_0B5380(func_0B2F78(&line), line.bottom, func_1439E8(0x15F9), scale, scale);
    func_0B35D8(0xFFFFFFFF);
    if (item == 0 || !func_025748(item, -1) || func_025770(item, -1) || func_024E48(item, -1))
        func_0B35D8(0xFF808080);
    func_0B9040(0x1E3, &line, 0.0f);
    func_0B4490(line.left, line.bottom, func_1439E8(0x15F7), scale, scale);
    func_0B35D8(0xFFFFFFFF);
    if (item != 0 && func_025748(item, -1) && !func_025770(item, -1)) {
        int record = func_024EA8(item, D_002844C8);
        ItemInfo *info = func_024EF0(item, -1);
        int key;

        if (record != 0 && info != 0) {
            func_0B9040(0x1E8, &line, 0.0f);
            strncpy(text, func_1439E8(info->name), sizeof(text));
            func_143838(text, 0x40);
            func_0B41F8(line.left, line.bottom, text);
            if (D_00247D2C != 0) {
                D_003781B0.text = func_1439E8(info->description);
                func_0B5E38(&D_003781B0);
            }
        }
        func_0BD750(&D_00247D60);
        func_0B9040(0x1E0, &status, 0.0f);
        key = func_024E48(item, -1) ? 0x1735 : 0x1734;
        func_0B50C8(func_0B2F78(&status), status.bottom, func_1439E8(key));
    }
    if (D_00247D2C == 0) {
        for (page = 0; page < 2; page++) {
            unsigned int column;

            for (column = 0; column < 4; column++) {
                int slot = D_00247D88[page][column];

                if (slot != 0) {
                    ItemInfo *info = func_024EF0(slot, -1);

                    if (info != 0 && func_025748(slot, -1) && !func_025770(slot, -1)) {
                        func_0B9040(column + GetRowLayout(page), &line, 0.0f);
                        func_0B7E88(info->icon, &line, 0xFFFFFFFF);
                    }
                }
            }
        }
        if (D_00247D20 >= 0) {
            func_0B8F90(target, 1);
            DrawSprite(target, 2, func_0BD750(&D_00247D60));
            func_0B8F90(target, 0);
        }
    }
    func_0CBE78();
}
