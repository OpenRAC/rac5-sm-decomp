/* RAC5 role
 * Symbol: func_0C1890
 * Name: DrawQuickSelectPage
 * Kind: inferred
 * Subsystem: Pause menu / Quick select
 * Confidence: medium
 * Behavior: Draws the menu page that assigns items to the two quick select
 *   groups of four slots. It switches the frame sprites, draws the sprite
 *   under the cursor, writes the button captions, which are grey when the item
 *   under the cursor cannot be used, then shows the name, the description or
 *   the status line of that item, the icons of all slots and the sprite of the
 *   target slot. It ends with the page's scene drawing in func_0C0D38.
 * Evidence: D_00217548 is a table of two groups of four item numbers read
 *   with the cursor values D_002174DC and D_002174D8; func_024540 returns the
 *   item text record and func_024D98 and func_024DC0 test the state of the
 *   item; func_130878 returns localized text. The meaning of the flag
 *   D_002174EC (it disables the slots and shows the description) is only
 *   partly known.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C25A0
 */

/* LEVEL_03.REL:0x0C25A0 */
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
extern Settings *D_0020C62C;
extern int D_002174D8;
extern int D_002174DC;
extern int D_002174E0;
extern int D_002174E4;
extern unsigned char D_002174EC;
extern Blend D_002174F8;
extern Blend D_00217520;
extern int D_00217548[2][4];
extern int D_002500B8;
extern TextBox D_00343DB0;

extern int func_0AE3D8(unsigned int index, int enable);
extern void func_0AE828(int list, unsigned int color, float angle);
extern unsigned int func_0B28A0(const Blend *blend);
extern void func_0A8A10(unsigned int color);
extern void func_0AF180(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern void func_0A8A20(unsigned int color);
extern int func_0AE488(unsigned int id, Rect *out, float value);
extern int func_0A8400(Rect *rect);
extern char *func_130878(int key);
extern void func_0AA510(short x, short y, char *text);
extern void func_0AAE78(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0A98D8(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0AA7C8(short x, short y, char *text, float scale_x, float scale_y);
extern int func_024D98(int slot, int offset);
extern int func_024DC0(int slot, int offset);
extern GadgetRecord *func_024498(unsigned int slot, int offset);
extern int func_0244F8(int slot, int offset);
extern ItemInfo *func_024540(unsigned int slot, int offset);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_1306C8(char *text, unsigned int count);
extern void func_0A9640(short x, short y, char *text);
extern void func_0AB280(TextBox *box);
extern void func_0AD2D0(int icon, Rect *rect, unsigned int color);
extern void func_0C0D38(void);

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
    func_0AF180(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_0C1890(void)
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

    cursor = D_002174DC != 0 ? D_002174D8 + 0x3E3 : D_002174D8 + 0x3DF;
    target = D_002174E0 + GetRowSprite(D_002174E4);
    item = D_00217548[D_002174DC][D_002174D8];
    func_0AE3D8(0x3DC, D_002174EC);
    for (i = 0; i < 4; i++) {
        func_0AE3D8(i + 0x3DF, D_002174EC ^ 1);
        func_0AE3D8(i + 0x3E3, D_002174EC ^ 1);
    }
    func_0AE3D8(cursor, 0);
    if (D_002174EC != 0)
        func_0AE3D8(0x53C, 0);
    func_0AE828(0x31, 0xFFFFFFFF, 0.0f);
    func_0AE3D8(0x53C, 1);
    func_0AE3D8(cursor, 1);
    if (D_002174EC == 0) {
        func_0A8A10(func_0B28A0(&D_002174F8));
        DrawSprite(cursor, 4, 0xFFFFFFFF);
    }
    func_0A8A20(0xFFFFFFFF);
    func_0AE488(0x1E6, &line, 0.0f);
    func_0AA510(func_0A8400(&line), line.bottom, func_130878(0x15F1));
    scale = 1.0f;
    switch (D_0020C62C->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_0AE488(0x1E5, &line, 0.0f);
    func_0AAE78(line.right, line.bottom, func_130878(0x15FB), scale, scale);
    func_0AE488(0x1E4, &line, 0.0f);
    func_0A98D8(line.left, line.bottom, func_130878(0x15F8), scale, scale);
    if (item == 0 || !func_024D98(item, -1) || func_024DC0(item, -1))
        func_0A8A20(0xFF808080);
    func_0AE488(0x1E2, &line, 0.0f);
    func_0AA7C8(func_0A8400(&line), line.bottom, func_130878(0x15F9), scale, scale);
    func_0A8A20(0xFFFFFFFF);
    if (item == 0 || !func_024D98(item, -1) || func_024DC0(item, -1) || func_024498(item, -1))
        func_0A8A20(0xFF808080);
    func_0AE488(0x1E3, &line, 0.0f);
    func_0A98D8(line.left, line.bottom, func_130878(0x15F7), scale, scale);
    func_0A8A20(0xFFFFFFFF);
    if (item != 0 && func_024D98(item, -1) && !func_024DC0(item, -1)) {
        int record = func_0244F8(item, D_002500B8);
        ItemInfo *info = func_024540(item, -1);
        int key;

        if (record != 0 && info != 0) {
            func_0AE488(0x1E8, &line, 0.0f);
            strncpy(text, func_130878(info->name), sizeof(text));
            func_1306C8(text, 0x40);
            func_0A9640(line.left, line.bottom, text);
            if (D_002174EC != 0) {
                D_00343DB0.text = func_130878(info->description);
                func_0AB280(&D_00343DB0);
            }
        }
        func_0B28A0(&D_00217520);
        func_0AE488(0x1E0, &status, 0.0f);
        key = func_024498(item, -1) ? 0x1735 : 0x1734;
        func_0AA510(func_0A8400(&status), status.bottom, func_130878(key));
    }
    if (D_002174EC == 0) {
        for (page = 0; page < 2; page++) {
            unsigned int column;

            for (column = 0; column < 4; column++) {
                int slot = D_00217548[page][column];

                if (slot != 0) {
                    ItemInfo *info = func_024540(slot, -1);

                    if (info != 0 && func_024D98(slot, -1) && !func_024DC0(slot, -1)) {
                        func_0AE488(column + GetRowLayout(page), &line, 0.0f);
                        func_0AD2D0(info->icon, &line, 0xFFFFFFFF);
                    }
                }
            }
        }
        if (D_002174E0 >= 0) {
            func_0AE3D8(target, 1);
            DrawSprite(target, 2, func_0B28A0(&D_00217520));
            func_0AE3D8(target, 0);
        }
    }
    func_0C0D38();
}
