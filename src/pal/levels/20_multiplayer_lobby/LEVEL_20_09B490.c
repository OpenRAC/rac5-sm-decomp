/* RAC5 role
 * Symbol: func_09B490
 * Name: DrawQuickSelectPage
 * Kind: inferred
 * Subsystem: Pause menu / Quick select
 * Confidence: medium
 * Behavior: Draws the menu page that assigns items to the two quick select
 *   groups of four slots. It switches the frame sprites, draws the sprite
 *   under the cursor, writes the button captions, which are grey when the item
 *   under the cursor cannot be used, then shows the name, the description or
 *   the status line of that item, the icons of all slots and the sprite of the
 *   target slot. It ends with the page's scene drawing in func_09A938.
 * Evidence: D_0010F620 is a table of two groups of four item numbers read
 *   with the cursor values D_0010F5B4 and D_0010F5B0; func_01EE10 returns the
 *   item text record and func_01F590 and func_01F5B8 test the state of the
 *   item; func_0E2118 returns localized text. The meaning of the flag
 *   D_0010F5C4 (it disables the slots and shows the description) is only
 *   partly known.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x09C0C8
 */

/* LEVEL_20.REL:0x09C0C8 */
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
extern Settings *D_00104194;
extern int D_0010F5B0;
extern int D_0010F5B4;
extern int D_0010F5B8;
extern int D_0010F5BC;
extern unsigned char D_0010F5C4;
extern Blend D_0010F5D0;
extern Blend D_0010F5F8;
extern int D_0010F620[2][4];
extern int D_0013BB08;
extern TextBox D_0019A6B0;

extern int func_087440(unsigned int index, int enable);
extern void func_087890(int list, unsigned int color, float angle);
extern unsigned int func_08BB18(const Blend *blend);
extern void func_081A48(unsigned int color);
extern void func_0881E8(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern void func_081A58(unsigned int color);
extern int func_0874F0(unsigned int id, Rect *out, float value);
extern int func_081408(Rect *rect);
extern char *func_0E2118(int key);
extern void func_083578(short x, short y, char *text);
extern void func_083EE0(short x, short y, char *text, float scale_x, float scale_y);
extern void func_082940(short x, short y, char *text, float scale_x, float scale_y);
extern void func_083830(short x, short y, char *text, float scale_x, float scale_y);
extern int func_01F590(int slot, int offset);
extern int func_01F5B8(int slot, int offset);
extern GadgetRecord *func_01ED70(unsigned int slot, int offset);
extern int func_01EDC8(int slot, int offset);
extern ItemInfo *func_01EE10(unsigned int slot, int offset);
extern char *strncpy(char *out, const char *text, unsigned int length);
extern void func_0E1F68(char *text, unsigned int count);
extern void func_0826A8(short x, short y, char *text);
extern void func_0842E8(TextBox *box);
extern void func_086338(int icon, Rect *rect, unsigned int color);
extern void func_09A938(void);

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
    func_0881E8(id, align, 0, 0, 1.0f, 1.0f, 0.0f, color, 0.0f);
}

void func_09B490(void)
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

    cursor = D_0010F5B4 != 0 ? D_0010F5B0 + 0x3E3 : D_0010F5B0 + 0x3DF;
    target = D_0010F5B8 + GetRowSprite(D_0010F5BC);
    item = D_0010F620[D_0010F5B4][D_0010F5B0];
    func_087440(0x3DC, D_0010F5C4);
    for (i = 0; i < 4; i++) {
        func_087440(i + 0x3DF, D_0010F5C4 ^ 1);
        func_087440(i + 0x3E3, D_0010F5C4 ^ 1);
    }
    func_087440(cursor, 0);
    if (D_0010F5C4 != 0)
        func_087440(0x53C, 0);
    func_087890(0x31, 0xFFFFFFFF, 0.0f);
    func_087440(0x53C, 1);
    func_087440(cursor, 1);
    if (D_0010F5C4 == 0) {
        func_081A48(func_08BB18(&D_0010F5D0));
        DrawSprite(cursor, 4, 0xFFFFFFFF);
    }
    func_081A58(0xFFFFFFFF);
    func_0874F0(0x1E6, &line, 0.0f);
    func_083578(func_081408(&line), line.bottom, func_0E2118(0x15F1));
    scale = 1.0f;
    switch (D_00104194->language) {
    case 11:
        scale = 0.75f;
        break;
    case 2:
        scale = 0.9f;
        break;
    }
    func_0874F0(0x1E5, &line, 0.0f);
    func_083EE0(line.right, line.bottom, func_0E2118(0x15FB), scale, scale);
    func_0874F0(0x1E4, &line, 0.0f);
    func_082940(line.left, line.bottom, func_0E2118(0x15F8), scale, scale);
    if (item == 0 || !func_01F590(item, -1) || func_01F5B8(item, -1))
        func_081A58(0xFF808080);
    func_0874F0(0x1E2, &line, 0.0f);
    func_083830(func_081408(&line), line.bottom, func_0E2118(0x15F9), scale, scale);
    func_081A58(0xFFFFFFFF);
    if (item == 0 || !func_01F590(item, -1) || func_01F5B8(item, -1) || func_01ED70(item, -1))
        func_081A58(0xFF808080);
    func_0874F0(0x1E3, &line, 0.0f);
    func_082940(line.left, line.bottom, func_0E2118(0x15F7), scale, scale);
    func_081A58(0xFFFFFFFF);
    if (item != 0 && func_01F590(item, -1) && !func_01F5B8(item, -1)) {
        int record = func_01EDC8(item, D_0013BB08);
        ItemInfo *info = func_01EE10(item, -1);
        int key;

        if (record != 0 && info != 0) {
            func_0874F0(0x1E8, &line, 0.0f);
            strncpy(text, func_0E2118(info->name), sizeof(text));
            func_0E1F68(text, 0x40);
            func_0826A8(line.left, line.bottom, text);
            if (D_0010F5C4 != 0) {
                D_0019A6B0.text = func_0E2118(info->description);
                func_0842E8(&D_0019A6B0);
            }
        }
        func_08BB18(&D_0010F5F8);
        func_0874F0(0x1E0, &status, 0.0f);
        key = func_01ED70(item, -1) ? 0x1735 : 0x1734;
        func_083578(func_081408(&status), status.bottom, func_0E2118(key));
    }
    if (D_0010F5C4 == 0) {
        for (page = 0; page < 2; page++) {
            unsigned int column;

            for (column = 0; column < 4; column++) {
                int slot = D_0010F620[page][column];

                if (slot != 0) {
                    ItemInfo *info = func_01EE10(slot, -1);

                    if (info != 0 && func_01F590(slot, -1) && !func_01F5B8(slot, -1)) {
                        func_0874F0(column + GetRowLayout(page), &line, 0.0f);
                        func_086338(info->icon, &line, 0xFFFFFFFF);
                    }
                }
            }
        }
        if (D_0010F5B8 >= 0) {
            func_087440(target, 1);
            DrawSprite(target, 2, func_08BB18(&D_0010F5F8));
            func_087440(target, 0);
        }
    }
    func_09A938();
}
