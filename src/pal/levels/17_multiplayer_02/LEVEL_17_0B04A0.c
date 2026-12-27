/* RAC5 role
 * Symbol: func_0B04A0
 * Name: DrawQuickSelectPage
 * Kind: inferred
 * Subsystem: Pause menu / Quick select
 * Confidence: medium
 * Behavior: Draws the menu page that assigns items to the two quick select
 *   groups of four slots. It switches the frame sprites, draws the sprite
 *   under the cursor, writes the button captions, which are grey when the item
 *   under the cursor cannot be used, then shows the name, the description or
 *   the status line of that item, the icons of all slots and the sprite of the
 *   target slot. It ends with the page's scene drawing in func_0AF948.
 * Evidence: D_001A0540 is a table of two groups of four item numbers read
 *   with the cursor values D_001A04D4 and D_001A04D0; func_021A90 returns the
 *   item text record and func_022210 and func_022238 test the state of the
 *   item; func_10E8A8 returns localized text. The meaning of the flag
 *   D_001A04E4 (it disables the slots and shows the description) is only
 *   partly known.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B1148
 */

/* LEVEL_17.REL:0x0B1148 */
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
extern Settings *D_001950B4;
extern int D_001A04D0;
extern int D_001A04D4;
extern int D_001A04D8;
extern int D_001A04DC;
extern unsigned char D_001A04E4;
extern Blend D_001A04F0;
extern Blend D_001A0518;
extern int D_001A0540[2][4];
extern int D_001D5488;
extern TextBox D_00268170;

extern int func_09C240(unsigned int index, int enable);
extern void func_09C690(int list, unsigned int color, float angle);
extern unsigned int func_0A0918(const Blend *blend);
extern void func_096848(unsigned int color);
extern void func_09CFE8(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern void func_096858(unsigned int color);
extern int func_09C2F0(unsigned int id, Rect *out, float value);
extern int func_096208(Rect *rect);
extern char *func_10E8A8(int key);
extern void func_098378(short x, short y, char *text);
extern void func_098CE0(short x, short y, char *text, float scale_x, float scale_y);
extern void func_097740(short x, short y, char *text, float scale_x, float scale_y);
extern void func_098630(short x, short y, char *text, float scale_x, float scale_y);
extern int func_022210(int slot, int offset);
extern int func_022238(int slot, int offset);
extern GadgetRecord *func_0219F0(unsigned int slot, int offset);
extern int func_021A48(int slot, int offset);
extern ItemInfo *func_021A90(unsigned int slot, int offset);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_10E6F8(char *text, unsigned int count);
extern void func_0974A8(short x, short y, char *text);
extern void func_0990E8(TextBox *box);
extern void func_09B138(int icon, Rect *rect, unsigned int color);
extern void func_0AF948(void);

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
    func_09CFE8(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_0B04A0(void)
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

    cursor = D_001A04D4 != 0 ? D_001A04D0 + 0x3E3 : D_001A04D0 + 0x3DF;
    target = D_001A04D8 + GetRowSprite(D_001A04DC);
    item = D_001A0540[D_001A04D4][D_001A04D0];
    func_09C240(0x3DC, D_001A04E4);
    for (i = 0; i < 4; i++) {
        func_09C240(i + 0x3DF, D_001A04E4 ^ 1);
        func_09C240(i + 0x3E3, D_001A04E4 ^ 1);
    }
    func_09C240(cursor, 0);
    if (D_001A04E4 != 0)
        func_09C240(0x53C, 0);
    func_09C690(0x31, 0xFFFFFFFF, 0.0f);
    func_09C240(0x53C, 1);
    func_09C240(cursor, 1);
    if (D_001A04E4 == 0) {
        func_096848(func_0A0918(&D_001A04F0));
        DrawSprite(cursor, 4, 0xFFFFFFFF);
    }
    func_096858(0xFFFFFFFF);
    func_09C2F0(0x1E6, &line, 0.0f);
    func_098378(func_096208(&line), line.bottom, func_10E8A8(0x15F1));
    scale = 1.0f;
    switch (D_001950B4->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_09C2F0(0x1E5, &line, 0.0f);
    func_098CE0(line.right, line.bottom, func_10E8A8(0x15FB), scale, scale);
    func_09C2F0(0x1E4, &line, 0.0f);
    func_097740(line.left, line.bottom, func_10E8A8(0x15F8), scale, scale);
    if (item == 0 || !func_022210(item, -1) || func_022238(item, -1))
        func_096858(0xFF808080);
    func_09C2F0(0x1E2, &line, 0.0f);
    func_098630(func_096208(&line), line.bottom, func_10E8A8(0x15F9), scale, scale);
    func_096858(0xFFFFFFFF);
    if (item == 0 || !func_022210(item, -1) || func_022238(item, -1) || func_0219F0(item, -1))
        func_096858(0xFF808080);
    func_09C2F0(0x1E3, &line, 0.0f);
    func_097740(line.left, line.bottom, func_10E8A8(0x15F7), scale, scale);
    func_096858(0xFFFFFFFF);
    if (item != 0 && func_022210(item, -1) && !func_022238(item, -1)) {
        int record = func_021A48(item, D_001D5488);
        ItemInfo *info = func_021A90(item, -1);
        int key;

        if (record != 0 && info != 0) {
            func_09C2F0(0x1E8, &line, 0.0f);
            strncpy(text, func_10E8A8(info->name), sizeof(text));
            func_10E6F8(text, 0x40);
            func_0974A8(line.left, line.bottom, text);
            if (D_001A04E4 != 0) {
                D_00268170.text = func_10E8A8(info->description);
                func_0990E8(&D_00268170);
            }
        }
        func_0A0918(&D_001A0518);
        func_09C2F0(0x1E0, &status, 0.0f);
        key = func_0219F0(item, -1) ? 0x1735 : 0x1734;
        func_098378(func_096208(&status), status.bottom, func_10E8A8(key));
    }
    if (D_001A04E4 == 0) {
        for (page = 0; page < 2; page++) {
            unsigned int column;

            for (column = 0; column < 4; column++) {
                int slot = D_001A0540[page][column];

                if (slot != 0) {
                    ItemInfo *info = func_021A90(slot, -1);

                    if (info != 0 && func_022210(slot, -1) && !func_022238(slot, -1)) {
                        func_09C2F0(column + GetRowLayout(page), &line, 0.0f);
                        func_09B138(info->icon, &line, 0xFFFFFFFF);
                    }
                }
            }
        }
        if (D_001A04D8 >= 0) {
            func_09C240(target, 1);
            DrawSprite(target, 2, func_0A0918(&D_001A0518));
            func_09C240(target, 0);
        }
    }
    func_0AF948();
}
