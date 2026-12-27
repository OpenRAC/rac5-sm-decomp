/* RAC5 role
 * Symbol: func_0B0F60
 * Name: DrawQuickSelectPage
 * Kind: inferred
 * Subsystem: Pause menu / Quick select
 * Confidence: medium
 * Behavior: Draws the menu page that assigns items to the two quick select
 *   groups of four slots. It switches the frame sprites, draws the sprite
 *   under the cursor, writes the button captions, which are grey when the item
 *   under the cursor cannot be used, then shows the name, the description or
 *   the status line of that item, the icons of all slots and the sprite of the
 *   target slot. It ends with the page's scene drawing in func_0B0408.
 * Evidence: D_001ACF40 is a table of two groups of four item numbers read
 *   with the cursor values D_001ACED4 and D_001ACED0; func_022110 returns the
 *   item text record and func_022890 and func_0228B8 test the state of the
 *   item; func_10F330 returns localized text. The meaning of the flag
 *   D_001ACEE4 (it disables the slots and shows the description) is only
 *   partly known.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B1C08
 */

/* LEVEL_16.REL:0x0B1C08 */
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
extern Settings *D_001A1AB4;
extern int D_001ACED0;
extern int D_001ACED4;
extern int D_001ACED8;
extern int D_001ACEDC;
extern unsigned char D_001ACEE4;
extern Blend D_001ACEF0;
extern Blend D_001ACF18;
extern int D_001ACF40[2][4];
extern int D_001E4188;
extern TextBox D_00276E70;

extern int func_09CD48(unsigned int index, int enable);
extern void func_09D198(int list, unsigned int color, float angle);
extern unsigned int func_0A1420(const Blend *blend);
extern void func_097350(unsigned int color);
extern void func_09DAF0(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern void func_097360(unsigned int color);
extern int func_09CDF8(unsigned int id, Rect *out, float value);
extern int func_096D10(Rect *rect);
extern char *func_10F330(int key);
extern void func_098E80(short x, short y, char *text);
extern void func_0997E8(short x, short y, char *text, float scale_x, float scale_y);
extern void func_098248(short x, short y, char *text, float scale_x, float scale_y);
extern void func_099138(short x, short y, char *text, float scale_x, float scale_y);
extern int func_022890(int slot, int offset);
extern int func_0228B8(int slot, int offset);
extern GadgetRecord *func_022070(unsigned int slot, int offset);
extern int func_0220C8(int slot, int offset);
extern ItemInfo *func_022110(unsigned int slot, int offset);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_10F180(char *text, unsigned int count);
extern void func_097FB0(short x, short y, char *text);
extern void func_099BF0(TextBox *box);
extern void func_09BC40(int icon, Rect *rect, unsigned int color);
extern void func_0B0408(void);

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
    func_09DAF0(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_0B0F60(void)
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

    cursor = D_001ACED4 != 0 ? D_001ACED0 + 0x3E3 : D_001ACED0 + 0x3DF;
    target = D_001ACED8 + GetRowSprite(D_001ACEDC);
    item = D_001ACF40[D_001ACED4][D_001ACED0];
    func_09CD48(0x3DC, D_001ACEE4);
    for (i = 0; i < 4; i++) {
        func_09CD48(i + 0x3DF, D_001ACEE4 ^ 1);
        func_09CD48(i + 0x3E3, D_001ACEE4 ^ 1);
    }
    func_09CD48(cursor, 0);
    if (D_001ACEE4 != 0)
        func_09CD48(0x53C, 0);
    func_09D198(0x31, 0xFFFFFFFF, 0.0f);
    func_09CD48(0x53C, 1);
    func_09CD48(cursor, 1);
    if (D_001ACEE4 == 0) {
        func_097350(func_0A1420(&D_001ACEF0));
        DrawSprite(cursor, 4, 0xFFFFFFFF);
    }
    func_097360(0xFFFFFFFF);
    func_09CDF8(0x1E6, &line, 0.0f);
    func_098E80(func_096D10(&line), line.bottom, func_10F330(0x15F1));
    scale = 1.0f;
    switch (D_001A1AB4->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_09CDF8(0x1E5, &line, 0.0f);
    func_0997E8(line.right, line.bottom, func_10F330(0x15FB), scale, scale);
    func_09CDF8(0x1E4, &line, 0.0f);
    func_098248(line.left, line.bottom, func_10F330(0x15F8), scale, scale);
    if (item == 0 || !func_022890(item, -1) || func_0228B8(item, -1))
        func_097360(0xFF808080);
    func_09CDF8(0x1E2, &line, 0.0f);
    func_099138(func_096D10(&line), line.bottom, func_10F330(0x15F9), scale, scale);
    func_097360(0xFFFFFFFF);
    if (item == 0 || !func_022890(item, -1) || func_0228B8(item, -1) || func_022070(item, -1))
        func_097360(0xFF808080);
    func_09CDF8(0x1E3, &line, 0.0f);
    func_098248(line.left, line.bottom, func_10F330(0x15F7), scale, scale);
    func_097360(0xFFFFFFFF);
    if (item != 0 && func_022890(item, -1) && !func_0228B8(item, -1)) {
        int record = func_0220C8(item, D_001E4188);
        ItemInfo *info = func_022110(item, -1);
        int key;

        if (record != 0 && info != 0) {
            func_09CDF8(0x1E8, &line, 0.0f);
            strncpy(text, func_10F330(info->name), sizeof(text));
            func_10F180(text, 0x40);
            func_097FB0(line.left, line.bottom, text);
            if (D_001ACEE4 != 0) {
                D_00276E70.text = func_10F330(info->description);
                func_099BF0(&D_00276E70);
            }
        }
        func_0A1420(&D_001ACF18);
        func_09CDF8(0x1E0, &status, 0.0f);
        key = func_022070(item, -1) ? 0x1735 : 0x1734;
        func_098E80(func_096D10(&status), status.bottom, func_10F330(key));
    }
    if (D_001ACEE4 == 0) {
        for (page = 0; page < 2; page++) {
            unsigned int column;

            for (column = 0; column < 4; column++) {
                int slot = D_001ACF40[page][column];

                if (slot != 0) {
                    ItemInfo *info = func_022110(slot, -1);

                    if (info != 0 && func_022890(slot, -1) && !func_0228B8(slot, -1)) {
                        func_09CDF8(column + GetRowLayout(page), &line, 0.0f);
                        func_09BC40(info->icon, &line, 0xFFFFFFFF);
                    }
                }
            }
        }
        if (D_001ACED8 >= 0) {
            func_09CD48(target, 1);
            DrawSprite(target, 2, func_0A1420(&D_001ACF18));
            func_09CD48(target, 0);
        }
    }
    func_0B0408();
}
