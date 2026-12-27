/* RAC5 role
 * Symbol: func_0B0838
 * Name: DrawQuickSelectPage
 * Kind: inferred
 * Subsystem: Pause menu / Quick select
 * Confidence: medium
 * Behavior: Draws the menu page that assigns items to the two quick select
 *   groups of four slots. It switches the frame sprites, draws the sprite
 *   under the cursor, writes the button captions, which are grey when the item
 *   under the cursor cannot be used, then shows the name, the description or
 *   the status line of that item, the icons of all slots and the sprite of the
 *   target slot. It ends with the page's scene drawing in func_0AFCE0.
 * Evidence: D_001AE0C0 is a table of two groups of four item numbers read
 *   with the cursor values D_001AE054 and D_001AE050; func_021D50 returns the
 *   item text record and func_0224D0 and func_0224F8 test the state of the
 *   item; func_10F9D0 returns localized text. The meaning of the flag
 *   D_001AE064 (it disables the slots and shows the description) is only
 *   partly known.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B14E0
 */

/* LEVEL_19.REL:0x0B14E0 */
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
extern Settings *D_001A2C34;
extern int D_001AE050;
extern int D_001AE054;
extern int D_001AE058;
extern int D_001AE05C;
extern unsigned char D_001AE064;
extern Blend D_001AE070;
extern Blend D_001AE098;
extern int D_001AE0C0[2][4];
extern int D_001E4308;
extern TextBox D_00276FF0;

extern int func_09C5D8(unsigned int index, int enable);
extern void func_09CA28(int list, unsigned int color, float angle);
extern unsigned int func_0A0CB0(const Blend *blend);
extern void func_096BE0(unsigned int color);
extern void func_09D380(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern void func_096BF0(unsigned int color);
extern int func_09C688(unsigned int id, Rect *out, float value);
extern int func_0965A0(Rect *rect);
extern char *func_10F9D0(int key);
extern void func_098710(short x, short y, char *text);
extern void func_099078(short x, short y, char *text, float scale_x, float scale_y);
extern void func_097AD8(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0989C8(short x, short y, char *text, float scale_x, float scale_y);
extern int func_0224D0(int slot, int offset);
extern int func_0224F8(int slot, int offset);
extern GadgetRecord *func_021CB0(unsigned int slot, int offset);
extern int func_021D08(int slot, int offset);
extern ItemInfo *func_021D50(unsigned int slot, int offset);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_10F820(char *text, unsigned int count);
extern void func_097840(short x, short y, char *text);
extern void func_099480(TextBox *box);
extern void func_09B4D0(int icon, Rect *rect, unsigned int color);
extern void func_0AFCE0(void);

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
    func_09D380(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_0B0838(void)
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

    cursor = D_001AE054 != 0 ? D_001AE050 + 0x3E3 : D_001AE050 + 0x3DF;
    target = D_001AE058 + GetRowSprite(D_001AE05C);
    item = D_001AE0C0[D_001AE054][D_001AE050];
    func_09C5D8(0x3DC, D_001AE064);
    for (i = 0; i < 4; i++) {
        func_09C5D8(i + 0x3DF, D_001AE064 ^ 1);
        func_09C5D8(i + 0x3E3, D_001AE064 ^ 1);
    }
    func_09C5D8(cursor, 0);
    if (D_001AE064 != 0)
        func_09C5D8(0x53C, 0);
    func_09CA28(0x31, 0xFFFFFFFF, 0.0f);
    func_09C5D8(0x53C, 1);
    func_09C5D8(cursor, 1);
    if (D_001AE064 == 0) {
        func_096BE0(func_0A0CB0(&D_001AE070));
        DrawSprite(cursor, 4, 0xFFFFFFFF);
    }
    func_096BF0(0xFFFFFFFF);
    func_09C688(0x1E6, &line, 0.0f);
    func_098710(func_0965A0(&line), line.bottom, func_10F9D0(0x15F1));
    scale = 1.0f;
    switch (D_001A2C34->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_09C688(0x1E5, &line, 0.0f);
    func_099078(line.right, line.bottom, func_10F9D0(0x15FB), scale, scale);
    func_09C688(0x1E4, &line, 0.0f);
    func_097AD8(line.left, line.bottom, func_10F9D0(0x15F8), scale, scale);
    if (item == 0 || !func_0224D0(item, -1) || func_0224F8(item, -1))
        func_096BF0(0xFF808080);
    func_09C688(0x1E2, &line, 0.0f);
    func_0989C8(func_0965A0(&line), line.bottom, func_10F9D0(0x15F9), scale, scale);
    func_096BF0(0xFFFFFFFF);
    if (item == 0 || !func_0224D0(item, -1) || func_0224F8(item, -1) || func_021CB0(item, -1))
        func_096BF0(0xFF808080);
    func_09C688(0x1E3, &line, 0.0f);
    func_097AD8(line.left, line.bottom, func_10F9D0(0x15F7), scale, scale);
    func_096BF0(0xFFFFFFFF);
    if (item != 0 && func_0224D0(item, -1) && !func_0224F8(item, -1)) {
        int record = func_021D08(item, D_001E4308);
        ItemInfo *info = func_021D50(item, -1);
        int key;

        if (record != 0 && info != 0) {
            func_09C688(0x1E8, &line, 0.0f);
            strncpy(text, func_10F9D0(info->name), sizeof(text));
            func_10F820(text, 0x40);
            func_097840(line.left, line.bottom, text);
            if (D_001AE064 != 0) {
                D_00276FF0.text = func_10F9D0(info->description);
                func_099480(&D_00276FF0);
            }
        }
        func_0A0CB0(&D_001AE098);
        func_09C688(0x1E0, &status, 0.0f);
        key = func_021CB0(item, -1) ? 0x1735 : 0x1734;
        func_098710(func_0965A0(&status), status.bottom, func_10F9D0(key));
    }
    if (D_001AE064 == 0) {
        for (page = 0; page < 2; page++) {
            unsigned int column;

            for (column = 0; column < 4; column++) {
                int slot = D_001AE0C0[page][column];

                if (slot != 0) {
                    ItemInfo *info = func_021D50(slot, -1);

                    if (info != 0 && func_0224D0(slot, -1) && !func_0224F8(slot, -1)) {
                        func_09C688(column + GetRowLayout(page), &line, 0.0f);
                        func_09B4D0(info->icon, &line, 0xFFFFFFFF);
                    }
                }
            }
        }
        if (D_001AE058 >= 0) {
            func_09C5D8(target, 1);
            DrawSprite(target, 2, func_0A0CB0(&D_001AE098));
            func_09C5D8(target, 0);
        }
    }
    func_0AFCE0();
}
