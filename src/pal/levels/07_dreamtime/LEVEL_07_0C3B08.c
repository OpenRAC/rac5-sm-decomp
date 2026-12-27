/* RAC5 role
 * Symbol: func_0C3B08
 * Name: DrawQuickSelectPage
 * Kind: inferred
 * Subsystem: Pause menu / Quick select
 * Confidence: medium
 * Behavior: Draws the menu page that assigns items to the two quick select
 *   groups of four slots. It switches the frame sprites, draws the sprite
 *   under the cursor, writes the button captions, which are grey when the item
 *   under the cursor cannot be used, then shows the name, the description or
 *   the status line of that item, the icons of all slots and the sprite of the
 *   target slot. It ends with the page's scene drawing in func_0C2FB0.
 * Evidence: D_002131C8 is a table of two groups of four item numbers read
 *   with the cursor values D_0021315C and D_00213158; func_024C38 returns the
 *   item text record and func_025490 and func_0254B8 test the state of the
 *   item; func_1354B0 returns localized text. The meaning of the flag
 *   D_0021316C (it disables the slots and shows the description) is only
 *   partly known.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0C4818
 */

/* LEVEL_07.REL:0x0C4818 */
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
extern Settings *D_002082AC;
extern int D_00213158;
extern int D_0021315C;
extern int D_00213160;
extern int D_00213164;
extern unsigned char D_0021316C;
extern Blend D_00213178;
extern Blend D_002131A0;
extern int D_002131C8[2][4];
extern int D_0024AB38;
extern TextBox D_0033E830;

extern int func_0B0658(unsigned int index, int enable);
extern void func_0B0AA8(int list, unsigned int color, float angle);
extern unsigned int func_0B4B18(const Blend *blend);
extern void func_0AAC90(unsigned int color);
extern void func_0B1400(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern void func_0AACA0(unsigned int color);
extern int func_0B0708(unsigned int id, Rect *out, float value);
extern int func_0AA680(Rect *rect);
extern char *func_1354B0(int key);
extern void func_0AC790(short x, short y, char *text);
extern void func_0AD0F8(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0ABB58(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0ACA48(short x, short y, char *text, float scale_x, float scale_y);
extern int func_025490(int slot, int offset);
extern int func_0254B8(int slot, int offset);
extern GadgetRecord *func_024B90(unsigned int slot, int offset);
extern int func_024BF0(int slot, int offset);
extern ItemInfo *func_024C38(unsigned int slot, int offset);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_135300(char *text, unsigned int count);
extern void func_0AB8C0(short x, short y, char *text);
extern void func_0AD500(TextBox *box);
extern void func_0AF550(int icon, Rect *rect, unsigned int color);
extern void func_0C2FB0(void);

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
    func_0B1400(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_0C3B08(void)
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

    cursor = D_0021315C != 0 ? D_00213158 + 0x3E3 : D_00213158 + 0x3DF;
    target = D_00213160 + GetRowSprite(D_00213164);
    item = D_002131C8[D_0021315C][D_00213158];
    func_0B0658(0x3DC, D_0021316C);
    for (i = 0; i < 4; i++) {
        func_0B0658(i + 0x3DF, D_0021316C ^ 1);
        func_0B0658(i + 0x3E3, D_0021316C ^ 1);
    }
    func_0B0658(cursor, 0);
    if (D_0021316C != 0)
        func_0B0658(0x53C, 0);
    func_0B0AA8(0x31, 0xFFFFFFFF, 0.0f);
    func_0B0658(0x53C, 1);
    func_0B0658(cursor, 1);
    if (D_0021316C == 0) {
        func_0AAC90(func_0B4B18(&D_00213178));
        DrawSprite(cursor, 4, 0xFFFFFFFF);
    }
    func_0AACA0(0xFFFFFFFF);
    func_0B0708(0x1E6, &line, 0.0f);
    func_0AC790(func_0AA680(&line), line.bottom, func_1354B0(0x15F1));
    scale = 1.0f;
    switch (D_002082AC->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_0B0708(0x1E5, &line, 0.0f);
    func_0AD0F8(line.right, line.bottom, func_1354B0(0x15FB), scale, scale);
    func_0B0708(0x1E4, &line, 0.0f);
    func_0ABB58(line.left, line.bottom, func_1354B0(0x15F8), scale, scale);
    if (item == 0 || !func_025490(item, -1) || func_0254B8(item, -1))
        func_0AACA0(0xFF808080);
    func_0B0708(0x1E2, &line, 0.0f);
    func_0ACA48(func_0AA680(&line), line.bottom, func_1354B0(0x15F9), scale, scale);
    func_0AACA0(0xFFFFFFFF);
    if (item == 0 || !func_025490(item, -1) || func_0254B8(item, -1) || func_024B90(item, -1))
        func_0AACA0(0xFF808080);
    func_0B0708(0x1E3, &line, 0.0f);
    func_0ABB58(line.left, line.bottom, func_1354B0(0x15F7), scale, scale);
    func_0AACA0(0xFFFFFFFF);
    if (item != 0 && func_025490(item, -1) && !func_0254B8(item, -1)) {
        int record = func_024BF0(item, D_0024AB38);
        ItemInfo *info = func_024C38(item, -1);
        int key;

        if (record != 0 && info != 0) {
            func_0B0708(0x1E8, &line, 0.0f);
            strncpy(text, func_1354B0(info->name), sizeof(text));
            func_135300(text, 0x40);
            func_0AB8C0(line.left, line.bottom, text);
            if (D_0021316C != 0) {
                D_0033E830.text = func_1354B0(info->description);
                func_0AD500(&D_0033E830);
            }
        }
        func_0B4B18(&D_002131A0);
        func_0B0708(0x1E0, &status, 0.0f);
        key = func_024B90(item, -1) ? 0x1735 : 0x1734;
        func_0AC790(func_0AA680(&status), status.bottom, func_1354B0(key));
    }
    if (D_0021316C == 0) {
        for (page = 0; page < 2; page++) {
            unsigned int column;

            for (column = 0; column < 4; column++) {
                int slot = D_002131C8[page][column];

                if (slot != 0) {
                    ItemInfo *info = func_024C38(slot, -1);

                    if (info != 0 && func_025490(slot, -1) && !func_0254B8(slot, -1)) {
                        func_0B0708(column + GetRowLayout(page), &line, 0.0f);
                        func_0AF550(info->icon, &line, 0xFFFFFFFF);
                    }
                }
            }
        }
        if (D_00213160 >= 0) {
            func_0B0658(target, 1);
            DrawSprite(target, 2, func_0B4B18(&D_002131A0));
            func_0B0658(target, 0);
        }
    }
    func_0C2FB0();
}
