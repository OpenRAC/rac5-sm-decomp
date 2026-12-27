/* RAC5 role
 * Symbol: func_0C1AA8
 * Name: DrawQuickSelectPage
 * Kind: inferred
 * Subsystem: Pause menu / Quick select
 * Confidence: medium
 * Behavior: Draws the menu page that assigns items to the two quick select
 *   groups of four slots. It switches the frame sprites, draws the sprite
 *   under the cursor, writes the button captions, which are grey when the item
 *   under the cursor cannot be used, then shows the name, the description or
 *   the status line of that item, the icons of all slots and the sprite of the
 *   target slot. It ends with the page's scene drawing in func_0C0F50.
 *   Languages 2 and 11 reduce the label scale to 0.9 and 0.75.
 * Evidence: D_001FEEC8 is a table of two groups of four item numbers read
 *   with the cursor values D_001FEE5C and D_001FEE58; func_024670 returns the
 *   item text record and func_024EC8 and func_024EF0 test the state of the
 *   item; func_1324B0 returns localized text. The meaning of the flag
 *   D_001FEE6C (it disables the slots and shows the description) is only
 *   partly known.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C27B8
 */

/* LEVEL_01.REL:0x0C27B8 */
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
extern Settings *D_001F3FAC;
extern int D_001FEE58;
extern int D_001FEE5C;
extern int D_001FEE60;
extern int D_001FEE64;
extern unsigned char D_001FEE6C;
extern Blend D_001FEE78;
extern Blend D_001FEEA0;
extern int D_001FEEC8[2][4];
extern int D_00235238;
extern TextBox D_00328F30;

extern int func_0AE658(unsigned int index, int enable);
extern void func_0AEAA8(int list, unsigned int color, float angle);
extern unsigned int func_0B2AB8(const Blend *blend);
extern void func_0A8C90(unsigned int color);
extern void func_0AF400(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern void func_0A8CA0(unsigned int color);
extern int func_0AE708(unsigned int id, Rect *out, float value);
extern int func_0A8680(Rect *rect);
extern char *func_1324B0(int key);
extern void func_0AA790(short x, short y, char *text);
extern void func_0AB0F8(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0A9B58(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0AAA48(short x, short y, char *text, float scale_x, float scale_y);
extern int func_024EC8(int slot, int offset);
extern int func_024EF0(int slot, int offset);
extern GadgetRecord *func_0245C8(unsigned int slot, int offset);
extern int func_024628(int slot, int offset);
extern ItemInfo *func_024670(unsigned int slot, int offset);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_132300(char *text, unsigned int count);
extern void func_0A98C0(short x, short y, char *text);
extern void func_0AB500(TextBox *box);
extern void func_0AD550(int icon, Rect *rect, unsigned int color);
extern void func_0C0F50(void);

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
    func_0AF400(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_0C1AA8(void)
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

    cursor = D_001FEE5C != 0 ? D_001FEE58 + 0x3E3 : D_001FEE58 + 0x3DF;
    target = D_001FEE60 + GetRowSprite(D_001FEE64);
    item = D_001FEEC8[D_001FEE5C][D_001FEE58];
    func_0AE658(0x3DC, D_001FEE6C);
    for (i = 0; i < 4; i++) {
        func_0AE658(i + 0x3DF, D_001FEE6C ^ 1);
        func_0AE658(i + 0x3E3, D_001FEE6C ^ 1);
    }
    func_0AE658(cursor, 0);
    if (D_001FEE6C != 0)
        func_0AE658(0x53C, 0);
    func_0AEAA8(0x31, 0xFFFFFFFF, 0.0f);
    func_0AE658(0x53C, 1);
    func_0AE658(cursor, 1);
    if (D_001FEE6C == 0) {
        func_0A8C90(func_0B2AB8(&D_001FEE78));
        DrawSprite(cursor, 4, 0xFFFFFFFF);
    }
    func_0A8CA0(0xFFFFFFFF);
    func_0AE708(0x1E6, &line, 0.0f);
    func_0AA790(func_0A8680(&line), line.bottom, func_1324B0(0x15F1));
    scale = 1.0f;
    switch (D_001F3FAC->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_0AE708(0x1E5, &line, 0.0f);
    func_0AB0F8(line.right, line.bottom, func_1324B0(0x15FB), scale, scale);
    func_0AE708(0x1E4, &line, 0.0f);
    func_0A9B58(line.left, line.bottom, func_1324B0(0x15F8), scale, scale);
    if (item == 0 || !func_024EC8(item, -1) || func_024EF0(item, -1))
        func_0A8CA0(0xFF808080);
    func_0AE708(0x1E2, &line, 0.0f);
    func_0AAA48(func_0A8680(&line), line.bottom, func_1324B0(0x15F9), scale, scale);
    func_0A8CA0(0xFFFFFFFF);
    if (item == 0 || !func_024EC8(item, -1) || func_024EF0(item, -1) || func_0245C8(item, -1))
        func_0A8CA0(0xFF808080);
    func_0AE708(0x1E3, &line, 0.0f);
    func_0A9B58(line.left, line.bottom, func_1324B0(0x15F7), scale, scale);
    func_0A8CA0(0xFFFFFFFF);
    if (item != 0 && func_024EC8(item, -1) && !func_024EF0(item, -1)) {
        int record = func_024628(item, D_00235238);
        ItemInfo *info = func_024670(item, -1);
        int key;

        if (record != 0 && info != 0) {
            func_0AE708(0x1E8, &line, 0.0f);
            strncpy(text, func_1324B0(info->name), sizeof(text));
            func_132300(text, 0x40);
            func_0A98C0(line.left, line.bottom, text);
            if (D_001FEE6C != 0) {
                D_00328F30.text = func_1324B0(info->description);
                func_0AB500(&D_00328F30);
            }
        }
        func_0B2AB8(&D_001FEEA0);
        func_0AE708(0x1E0, &status, 0.0f);
        key = func_0245C8(item, -1) ? 0x1735 : 0x1734;
        func_0AA790(func_0A8680(&status), status.bottom, func_1324B0(key));
    }
    if (D_001FEE6C == 0) {
        for (page = 0; page < 2; page++) {
            unsigned int column;

            for (column = 0; column < 4; column++) {
                int slot = D_001FEEC8[page][column];

                if (slot != 0) {
                    ItemInfo *info = func_024670(slot, -1);

                    if (info != 0 && func_024EC8(slot, -1) && !func_024EF0(slot, -1)) {
                        func_0AE708(column + GetRowLayout(page), &line, 0.0f);
                        func_0AD550(info->icon, &line, 0xFFFFFFFF);
                    }
                }
            }
        }
        if (D_001FEE60 >= 0) {
            func_0AE658(target, 1);
            DrawSprite(target, 2, func_0B2AB8(&D_001FEEA0));
            func_0AE658(target, 0);
        }
    }
    func_0C0F50();
}
