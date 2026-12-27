/* RAC5 role
 * Symbol: func_0C2DF8
 * Name: DrawQuickSelectPage
 * Kind: inferred
 * Subsystem: Pause menu / Quick select
 * Confidence: medium
 * Behavior: Draws the menu page that assigns items to the two quick select
 *   groups of four slots. It switches the frame sprites, draws the sprite
 *   under the cursor, writes the button captions, which are grey when the item
 *   under the cursor cannot be used, then shows the name, the description or
 *   the status line of that item, the icons of all slots and the sprite of the
 *   target slot. It ends with the page's scene drawing in func_0C22A0.
 * Evidence: D_00207EC8 is a table of two groups of four item numbers read
 *   with the cursor values D_00207E5C and D_00207E58; func_023FD8 returns the
 *   item text record and func_024830 and func_024858 test the state of the
 *   item; func_130310 returns localized text. The meaning of the flag
 *   D_00207E6C (it disables the slots and shows the description) is only
 *   partly known.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0C3B08
 */

/* LEVEL_10.REL:0x0C3B08 */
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
extern Settings *D_001FCFAC;
extern int D_00207E58;
extern int D_00207E5C;
extern int D_00207E60;
extern int D_00207E64;
extern unsigned char D_00207E6C;
extern Blend D_00207E78;
extern Blend D_00207EA0;
extern int D_00207EC8[2][4];
extern int D_0023E638;
extern TextBox D_00332330;

extern int func_0AF770(unsigned int index, int enable);
extern void func_0AFBC0(int list, unsigned int color, float angle);
extern unsigned int func_0B3C90(const Blend *blend);
extern void func_0A9DA8(unsigned int color);
extern void func_0B0518(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern void func_0A9DB8(unsigned int color);
extern int func_0AF820(unsigned int id, Rect *out, float value);
extern int func_0A9798(Rect *rect);
extern char *func_130310(int key);
extern void func_0AB8A8(short x, short y, char *text);
extern void func_0AC210(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0AAC70(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0ABB60(short x, short y, char *text, float scale_x, float scale_y);
extern int func_024830(int slot, int offset);
extern int func_024858(int slot, int offset);
extern GadgetRecord *func_023F30(unsigned int slot, int offset);
extern int func_023F90(int slot, int offset);
extern ItemInfo *func_023FD8(unsigned int slot, int offset);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_130160(char *text, unsigned int count);
extern void func_0AA9D8(short x, short y, char *text);
extern void func_0AC618(TextBox *box);
extern void func_0AE668(int icon, Rect *rect, unsigned int color);
extern void func_0C22A0(void);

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
    func_0B0518(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_0C2DF8(void)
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

    cursor = D_00207E5C != 0 ? D_00207E58 + 0x3E3 : D_00207E58 + 0x3DF;
    target = D_00207E60 + GetRowSprite(D_00207E64);
    item = D_00207EC8[D_00207E5C][D_00207E58];
    func_0AF770(0x3DC, D_00207E6C);
    for (i = 0; i < 4; i++) {
        func_0AF770(i + 0x3DF, D_00207E6C ^ 1);
        func_0AF770(i + 0x3E3, D_00207E6C ^ 1);
    }
    func_0AF770(cursor, 0);
    if (D_00207E6C != 0)
        func_0AF770(0x53C, 0);
    func_0AFBC0(0x31, 0xFFFFFFFF, 0.0f);
    func_0AF770(0x53C, 1);
    func_0AF770(cursor, 1);
    if (D_00207E6C == 0) {
        func_0A9DA8(func_0B3C90(&D_00207E78));
        DrawSprite(cursor, 4, 0xFFFFFFFF);
    }
    func_0A9DB8(0xFFFFFFFF);
    func_0AF820(0x1E6, &line, 0.0f);
    func_0AB8A8(func_0A9798(&line), line.bottom, func_130310(0x15F1));
    scale = 1.0f;
    switch (D_001FCFAC->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_0AF820(0x1E5, &line, 0.0f);
    func_0AC210(line.right, line.bottom, func_130310(0x15FB), scale, scale);
    func_0AF820(0x1E4, &line, 0.0f);
    func_0AAC70(line.left, line.bottom, func_130310(0x15F8), scale, scale);
    if (item == 0 || !func_024830(item, -1) || func_024858(item, -1))
        func_0A9DB8(0xFF808080);
    func_0AF820(0x1E2, &line, 0.0f);
    func_0ABB60(func_0A9798(&line), line.bottom, func_130310(0x15F9), scale, scale);
    func_0A9DB8(0xFFFFFFFF);
    if (item == 0 || !func_024830(item, -1) || func_024858(item, -1) || func_023F30(item, -1))
        func_0A9DB8(0xFF808080);
    func_0AF820(0x1E3, &line, 0.0f);
    func_0AAC70(line.left, line.bottom, func_130310(0x15F7), scale, scale);
    func_0A9DB8(0xFFFFFFFF);
    if (item != 0 && func_024830(item, -1) && !func_024858(item, -1)) {
        int record = func_023F90(item, D_0023E638);
        ItemInfo *info = func_023FD8(item, -1);
        int key;

        if (record != 0 && info != 0) {
            func_0AF820(0x1E8, &line, 0.0f);
            strncpy(text, func_130310(info->name), sizeof(text));
            func_130160(text, 0x40);
            func_0AA9D8(line.left, line.bottom, text);
            if (D_00207E6C != 0) {
                D_00332330.text = func_130310(info->description);
                func_0AC618(&D_00332330);
            }
        }
        func_0B3C90(&D_00207EA0);
        func_0AF820(0x1E0, &status, 0.0f);
        key = func_023F30(item, -1) ? 0x1735 : 0x1734;
        func_0AB8A8(func_0A9798(&status), status.bottom, func_130310(key));
    }
    if (D_00207E6C == 0) {
        for (page = 0; page < 2; page++) {
            unsigned int column;

            for (column = 0; column < 4; column++) {
                int slot = D_00207EC8[page][column];

                if (slot != 0) {
                    ItemInfo *info = func_023FD8(slot, -1);

                    if (info != 0 && func_024830(slot, -1) && !func_024858(slot, -1)) {
                        func_0AF820(column + GetRowLayout(page), &line, 0.0f);
                        func_0AE668(info->icon, &line, 0xFFFFFFFF);
                    }
                }
            }
        }
        if (D_00207E60 >= 0) {
            func_0AF770(target, 1);
            DrawSprite(target, 2, func_0B3C90(&D_00207EA0));
            func_0AF770(target, 0);
        }
    }
    func_0C22A0();
}
