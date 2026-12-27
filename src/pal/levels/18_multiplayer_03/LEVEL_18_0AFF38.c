/* RAC5 role
 * Symbol: func_0AFF38
 * Name: DrawQuickSelectPage
 * Kind: inferred
 * Subsystem: Pause menu / Quick select
 * Confidence: medium
 * Behavior: Draws the menu page that assigns items to the two quick select
 *   groups of four slots. It switches the frame sprites, draws the sprite
 *   under the cursor, writes the button captions, which are grey when the item
 *   under the cursor cannot be used, then shows the name, the description or
 *   the status line of that item, the icons of all slots and the sprite of the
 *   target slot. It ends with the page's scene drawing in func_0AF3E0.
 * Evidence: D_001AE3C0 is a table of two groups of four item numbers read
 *   with the cursor values D_001AE354 and D_001AE350; func_021758 returns the
 *   item text record and func_021ED8 and func_021F00 test the state of the
 *   item; func_10DFE0 returns localized text. The meaning of the flag
 *   D_001AE364 (it disables the slots and shows the description) is only
 *   partly known.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B0BE0
 */

/* LEVEL_18.REL:0x0B0BE0 */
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
extern Settings *D_001A2F34;
extern int D_001AE350;
extern int D_001AE354;
extern int D_001AE358;
extern int D_001AE35C;
extern unsigned char D_001AE364;
extern Blend D_001AE370;
extern Blend D_001AE398;
extern int D_001AE3C0[2][4];
extern int D_001E4508;
extern TextBox D_002771F0;

extern int func_09BD58(unsigned int index, int enable);
extern void func_09C1A8(int list, unsigned int color, float angle);
extern unsigned int func_0A0430(const Blend *blend);
extern void func_096360(unsigned int color);
extern void func_09CB00(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern void func_096370(unsigned int color);
extern int func_09BE08(unsigned int id, Rect *out, float value);
extern int func_095D20(Rect *rect);
extern char *func_10DFE0(int key);
extern void func_097E90(short x, short y, char *text);
extern void func_0987F8(short x, short y, char *text, float scale_x, float scale_y);
extern void func_097258(short x, short y, char *text, float scale_x, float scale_y);
extern void func_098148(short x, short y, char *text, float scale_x, float scale_y);
extern int func_021ED8(int slot, int offset);
extern int func_021F00(int slot, int offset);
extern GadgetRecord *func_0216B8(unsigned int slot, int offset);
extern int func_021710(int slot, int offset);
extern ItemInfo *func_021758(unsigned int slot, int offset);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_10DE30(char *text, unsigned int count);
extern void func_096FC0(short x, short y, char *text);
extern void func_098C00(TextBox *box);
extern void func_09AC50(int icon, Rect *rect, unsigned int color);
extern void func_0AF3E0(void);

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
    func_09CB00(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_0AFF38(void)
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

    cursor = D_001AE354 != 0 ? D_001AE350 + 0x3E3 : D_001AE350 + 0x3DF;
    target = D_001AE358 + GetRowSprite(D_001AE35C);
    item = D_001AE3C0[D_001AE354][D_001AE350];
    func_09BD58(0x3DC, D_001AE364);
    for (i = 0; i < 4; i++) {
        func_09BD58(i + 0x3DF, D_001AE364 ^ 1);
        func_09BD58(i + 0x3E3, D_001AE364 ^ 1);
    }
    func_09BD58(cursor, 0);
    if (D_001AE364 != 0)
        func_09BD58(0x53C, 0);
    func_09C1A8(0x31, 0xFFFFFFFF, 0.0f);
    func_09BD58(0x53C, 1);
    func_09BD58(cursor, 1);
    if (D_001AE364 == 0) {
        func_096360(func_0A0430(&D_001AE370));
        DrawSprite(cursor, 4, 0xFFFFFFFF);
    }
    func_096370(0xFFFFFFFF);
    func_09BE08(0x1E6, &line, 0.0f);
    func_097E90(func_095D20(&line), line.bottom, func_10DFE0(0x15F1));
    scale = 1.0f;
    switch (D_001A2F34->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_09BE08(0x1E5, &line, 0.0f);
    func_0987F8(line.right, line.bottom, func_10DFE0(0x15FB), scale, scale);
    func_09BE08(0x1E4, &line, 0.0f);
    func_097258(line.left, line.bottom, func_10DFE0(0x15F8), scale, scale);
    if (item == 0 || !func_021ED8(item, -1) || func_021F00(item, -1))
        func_096370(0xFF808080);
    func_09BE08(0x1E2, &line, 0.0f);
    func_098148(func_095D20(&line), line.bottom, func_10DFE0(0x15F9), scale, scale);
    func_096370(0xFFFFFFFF);
    if (item == 0 || !func_021ED8(item, -1) || func_021F00(item, -1) || func_0216B8(item, -1))
        func_096370(0xFF808080);
    func_09BE08(0x1E3, &line, 0.0f);
    func_097258(line.left, line.bottom, func_10DFE0(0x15F7), scale, scale);
    func_096370(0xFFFFFFFF);
    if (item != 0 && func_021ED8(item, -1) && !func_021F00(item, -1)) {
        int record = func_021710(item, D_001E4508);
        ItemInfo *info = func_021758(item, -1);
        int key;

        if (record != 0 && info != 0) {
            func_09BE08(0x1E8, &line, 0.0f);
            strncpy(text, func_10DFE0(info->name), sizeof(text));
            func_10DE30(text, 0x40);
            func_096FC0(line.left, line.bottom, text);
            if (D_001AE364 != 0) {
                D_002771F0.text = func_10DFE0(info->description);
                func_098C00(&D_002771F0);
            }
        }
        func_0A0430(&D_001AE398);
        func_09BE08(0x1E0, &status, 0.0f);
        key = func_0216B8(item, -1) ? 0x1735 : 0x1734;
        func_097E90(func_095D20(&status), status.bottom, func_10DFE0(key));
    }
    if (D_001AE364 == 0) {
        for (page = 0; page < 2; page++) {
            unsigned int column;

            for (column = 0; column < 4; column++) {
                int slot = D_001AE3C0[page][column];

                if (slot != 0) {
                    ItemInfo *info = func_021758(slot, -1);

                    if (info != 0 && func_021ED8(slot, -1) && !func_021F00(slot, -1)) {
                        func_09BE08(column + GetRowLayout(page), &line, 0.0f);
                        func_09AC50(info->icon, &line, 0xFFFFFFFF);
                    }
                }
            }
        }
        if (D_001AE358 >= 0) {
            func_09BD58(target, 1);
            DrawSprite(target, 2, func_0A0430(&D_001AE398));
            func_09BD58(target, 0);
        }
    }
    func_0AF3E0();
}
