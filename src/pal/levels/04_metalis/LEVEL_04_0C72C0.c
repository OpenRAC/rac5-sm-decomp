/* RAC5 role
 * Symbol: func_0C72C0
 * Name: DrawQuickSelectPage
 * Kind: inferred
 * Subsystem: Pause menu / Quick select
 * Confidence: medium
 * Behavior: Draws the menu page that assigns items to the two quick select
 *   groups of four slots. It switches the frame sprites, draws the sprite
 *   under the cursor, writes the button captions, which are grey when the item
 *   under the cursor cannot be used, then shows the name, the description or
 *   the status line of that item, the icons of all slots and the sprite of the
 *   target slot. It ends with the page's scene drawing in func_0C6768.
 * Evidence: D_00218388 is a table of two groups of four item numbers read
 *   with the cursor values D_0021831C and D_00218318; func_0242F0 returns the
 *   item text record and func_024B48 and func_024B70 test the state of the
 *   item; func_13E930 returns localized text. The meaning of the flag
 *   D_0021832C (it disables the slots and shows the description) is only
 *   partly known.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0C7FD0
 */

/* LEVEL_04.REL:0x0C7FD0 */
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
extern Settings *D_0020D12C;
extern int D_00218318;
extern int D_0021831C;
extern int D_00218320;
extern int D_00218324;
extern unsigned char D_0021832C;
extern Blend D_00218338;
extern Blend D_00218360;
extern int D_00218388[2][4];
extern int D_0024FA48;
extern TextBox D_00343730;

extern int func_0B38A8(unsigned int index, int enable);
extern void func_0B3CF8(int list, unsigned int color, float angle);
extern unsigned int func_0B8068(const Blend *blend);
extern void func_0ADEE0(unsigned int color);
extern void func_0B4650(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern void func_0ADEF0(unsigned int color);
extern int func_0B3958(unsigned int id, Rect *out, float value);
extern int func_0AD890(Rect *rect);
extern char *func_13E930(int key);
extern void func_0AF9E0(short x, short y, char *text);
extern void func_0B0348(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0AEDA8(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0AFC98(short x, short y, char *text, float scale_x, float scale_y);
extern int func_024B48(int slot, int offset);
extern int func_024B70(int slot, int offset);
extern GadgetRecord *func_024248(unsigned int slot, int offset);
extern int func_0242A8(int slot, int offset);
extern ItemInfo *func_0242F0(unsigned int slot, int offset);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_13E780(char *text, unsigned int count);
extern void func_0AEB10(short x, short y, char *text);
extern void func_0B0750(TextBox *box);
extern void func_0B27A0(int icon, Rect *rect, unsigned int color);
extern void func_0C6768(void);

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
    func_0B4650(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_0C72C0(void)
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

    cursor = D_0021831C != 0 ? D_00218318 + 0x3E3 : D_00218318 + 0x3DF;
    target = D_00218320 + GetRowSprite(D_00218324);
    item = D_00218388[D_0021831C][D_00218318];
    func_0B38A8(0x3DC, D_0021832C);
    for (i = 0; i < 4; i++) {
        func_0B38A8(i + 0x3DF, D_0021832C ^ 1);
        func_0B38A8(i + 0x3E3, D_0021832C ^ 1);
    }
    func_0B38A8(cursor, 0);
    if (D_0021832C != 0)
        func_0B38A8(0x53C, 0);
    func_0B3CF8(0x31, 0xFFFFFFFF, 0.0f);
    func_0B38A8(0x53C, 1);
    func_0B38A8(cursor, 1);
    if (D_0021832C == 0) {
        func_0ADEE0(func_0B8068(&D_00218338));
        DrawSprite(cursor, 4, 0xFFFFFFFF);
    }
    func_0ADEF0(0xFFFFFFFF);
    func_0B3958(0x1E6, &line, 0.0f);
    func_0AF9E0(func_0AD890(&line), line.bottom, func_13E930(0x15F1));
    scale = 1.0f;
    switch (D_0020D12C->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_0B3958(0x1E5, &line, 0.0f);
    func_0B0348(line.right, line.bottom, func_13E930(0x15FB), scale, scale);
    func_0B3958(0x1E4, &line, 0.0f);
    func_0AEDA8(line.left, line.bottom, func_13E930(0x15F8), scale, scale);
    if (item == 0 || !func_024B48(item, -1) || func_024B70(item, -1))
        func_0ADEF0(0xFF808080);
    func_0B3958(0x1E2, &line, 0.0f);
    func_0AFC98(func_0AD890(&line), line.bottom, func_13E930(0x15F9), scale, scale);
    func_0ADEF0(0xFFFFFFFF);
    if (item == 0 || !func_024B48(item, -1) || func_024B70(item, -1) || func_024248(item, -1))
        func_0ADEF0(0xFF808080);
    func_0B3958(0x1E3, &line, 0.0f);
    func_0AEDA8(line.left, line.bottom, func_13E930(0x15F7), scale, scale);
    func_0ADEF0(0xFFFFFFFF);
    if (item != 0 && func_024B48(item, -1) && !func_024B70(item, -1)) {
        int record = func_0242A8(item, D_0024FA48);
        ItemInfo *info = func_0242F0(item, -1);
        int key;

        if (record != 0 && info != 0) {
            func_0B3958(0x1E8, &line, 0.0f);
            strncpy(text, func_13E930(info->name), sizeof(text));
            func_13E780(text, 0x40);
            func_0AEB10(line.left, line.bottom, text);
            if (D_0021832C != 0) {
                D_00343730.text = func_13E930(info->description);
                func_0B0750(&D_00343730);
            }
        }
        func_0B8068(&D_00218360);
        func_0B3958(0x1E0, &status, 0.0f);
        key = func_024248(item, -1) ? 0x1735 : 0x1734;
        func_0AF9E0(func_0AD890(&status), status.bottom, func_13E930(key));
    }
    if (D_0021832C == 0) {
        for (page = 0; page < 2; page++) {
            unsigned int column;

            for (column = 0; column < 4; column++) {
                int slot = D_00218388[page][column];

                if (slot != 0) {
                    ItemInfo *info = func_0242F0(slot, -1);

                    if (info != 0 && func_024B48(slot, -1) && !func_024B70(slot, -1)) {
                        func_0B3958(column + GetRowLayout(page), &line, 0.0f);
                        func_0B27A0(info->icon, &line, 0xFFFFFFFF);
                    }
                }
            }
        }
        if (D_00218320 >= 0) {
            func_0B38A8(target, 1);
            DrawSprite(target, 2, func_0B8068(&D_00218360));
            func_0B38A8(target, 0);
        }
    }
    func_0C6768();
}
