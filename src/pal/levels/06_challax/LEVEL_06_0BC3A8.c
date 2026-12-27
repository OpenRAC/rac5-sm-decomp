/* RAC5 role
 * Symbol: func_0BC3A8
 * Name: DrawQuickSelectPage
 * Kind: inferred
 * Subsystem: Pause menu / Quick select
 * Confidence: medium
 * Behavior: Draws the menu page that assigns items to the two quick select
 *   groups of four slots. It switches the frame sprites, draws the sprite
 *   under the cursor, writes the button captions, which are grey when the item
 *   under the cursor cannot be used, then shows the name, the description or
 *   the status line of that item, the icons of all slots and the sprite of the
 *   target slot. It ends with the page's scene drawing in func_0BB850.
 * Evidence: D_001EDDC8 is a table of two groups of four item numbers read
 *   with the cursor values D_001EDD5C and D_001EDD58; func_022D78 returns the
 *   item text record and func_0235D0 and func_0235F8 test the state of the
 *   item; func_128B80 returns localized text. The meaning of the flag
 *   D_001EDD6C (it disables the slots and shows the description) is only
 *   partly known.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0BD0A8
 */

/* LEVEL_06.REL:0x0BD0A8 */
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
extern Settings *D_001E2EAC;
extern int D_001EDD58;
extern int D_001EDD5C;
extern int D_001EDD60;
extern int D_001EDD64;
extern unsigned char D_001EDD6C;
extern Blend D_001EDD78;
extern Blend D_001EDDA0;
extern int D_001EDDC8[2][4];
extern int D_00221FB8;
extern TextBox D_00315CB0;

extern int func_0A8E28(unsigned int index, int enable);
extern void func_0A9278(int list, unsigned int color, float angle);
extern unsigned int func_0AD2F8(const Blend *blend);
extern void func_0A3460(unsigned int color);
extern void func_0A9BD0(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern void func_0A3470(unsigned int color);
extern int func_0A8ED8(unsigned int id, Rect *out, float value);
extern int func_0A2E50(Rect *rect);
extern char *func_128B80(int key);
extern void func_0A4F60(short x, short y, char *text);
extern void func_0A58C8(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0A4328(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0A5218(short x, short y, char *text, float scale_x, float scale_y);
extern int func_0235D0(int slot, int offset);
extern int func_0235F8(int slot, int offset);
extern GadgetRecord *func_022CD0(unsigned int slot, int offset);
extern int func_022D30(int slot, int offset);
extern ItemInfo *func_022D78(unsigned int slot, int offset);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_1289D0(char *text, unsigned int count);
extern void func_0A4090(short x, short y, char *text);
extern void func_0A5CD0(TextBox *box);
extern void func_0A7D20(int icon, Rect *rect, unsigned int color);
extern void func_0BB850(void);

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
    func_0A9BD0(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_0BC3A8(void)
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

    cursor = D_001EDD5C != 0 ? D_001EDD58 + 0x3E3 : D_001EDD58 + 0x3DF;
    target = D_001EDD60 + GetRowSprite(D_001EDD64);
    item = D_001EDDC8[D_001EDD5C][D_001EDD58];
    func_0A8E28(0x3DC, D_001EDD6C);
    for (i = 0; i < 4; i++) {
        func_0A8E28(i + 0x3DF, D_001EDD6C ^ 1);
        func_0A8E28(i + 0x3E3, D_001EDD6C ^ 1);
    }
    func_0A8E28(cursor, 0);
    if (D_001EDD6C != 0)
        func_0A8E28(0x53C, 0);
    func_0A9278(0x31, 0xFFFFFFFF, 0.0f);
    func_0A8E28(0x53C, 1);
    func_0A8E28(cursor, 1);
    if (D_001EDD6C == 0) {
        func_0A3460(func_0AD2F8(&D_001EDD78));
        DrawSprite(cursor, 4, 0xFFFFFFFF);
    }
    func_0A3470(0xFFFFFFFF);
    func_0A8ED8(0x1E6, &line, 0.0f);
    func_0A4F60(func_0A2E50(&line), line.bottom, func_128B80(0x15F1));
    scale = 1.0f;
    switch (D_001E2EAC->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_0A8ED8(0x1E5, &line, 0.0f);
    func_0A58C8(line.right, line.bottom, func_128B80(0x15FB), scale, scale);
    func_0A8ED8(0x1E4, &line, 0.0f);
    func_0A4328(line.left, line.bottom, func_128B80(0x15F8), scale, scale);
    if (item == 0 || !func_0235D0(item, -1) || func_0235F8(item, -1))
        func_0A3470(0xFF808080);
    func_0A8ED8(0x1E2, &line, 0.0f);
    func_0A5218(func_0A2E50(&line), line.bottom, func_128B80(0x15F9), scale, scale);
    func_0A3470(0xFFFFFFFF);
    if (item == 0 || !func_0235D0(item, -1) || func_0235F8(item, -1) || func_022CD0(item, -1))
        func_0A3470(0xFF808080);
    func_0A8ED8(0x1E3, &line, 0.0f);
    func_0A4328(line.left, line.bottom, func_128B80(0x15F7), scale, scale);
    func_0A3470(0xFFFFFFFF);
    if (item != 0 && func_0235D0(item, -1) && !func_0235F8(item, -1)) {
        int record = func_022D30(item, D_00221FB8);
        ItemInfo *info = func_022D78(item, -1);
        int key;

        if (record != 0 && info != 0) {
            func_0A8ED8(0x1E8, &line, 0.0f);
            strncpy(text, func_128B80(info->name), sizeof(text));
            func_1289D0(text, 0x40);
            func_0A4090(line.left, line.bottom, text);
            if (D_001EDD6C != 0) {
                D_00315CB0.text = func_128B80(info->description);
                func_0A5CD0(&D_00315CB0);
            }
        }
        func_0AD2F8(&D_001EDDA0);
        func_0A8ED8(0x1E0, &status, 0.0f);
        key = func_022CD0(item, -1) ? 0x1735 : 0x1734;
        func_0A4F60(func_0A2E50(&status), status.bottom, func_128B80(key));
    }
    if (D_001EDD6C == 0) {
        for (page = 0; page < 2; page++) {
            unsigned int column;

            for (column = 0; column < 4; column++) {
                int slot = D_001EDDC8[page][column];

                if (slot != 0) {
                    ItemInfo *info = func_022D78(slot, -1);

                    if (info != 0 && func_0235D0(slot, -1) && !func_0235F8(slot, -1)) {
                        func_0A8ED8(column + GetRowLayout(page), &line, 0.0f);
                        func_0A7D20(info->icon, &line, 0xFFFFFFFF);
                    }
                }
            }
        }
        if (D_001EDD60 >= 0) {
            func_0A8E28(target, 1);
            DrawSprite(target, 2, func_0AD2F8(&D_001EDDA0));
            func_0A8E28(target, 0);
        }
    }
    func_0BB850();
}
