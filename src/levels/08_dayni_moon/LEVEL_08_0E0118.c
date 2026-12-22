/* RAC5 role
 * Symbol: func_0E0118
 * Name: FillSlotMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills a menu with four rows, one per item slot. Each row gets an
 *   icon in its record, a text with a name and a number, and two more values
 *   for the other columns. Row 0 shows a fixed text when func_140648 returns 0
 *   for index 0 in the current level. The last row shows a two part message
 *   instead of the number in levels 3 and 0x16, or 6 and 0x17, when
 *   func_000520 returns 0. Rows 1 to 3 are marked when func_140648 is not 0
 *   for index 0 to 2. At the end the frame of the menu is set up from a named
 *   rectangle with a translucent colour.
 * Evidence: The table D_0024DD00 has four rows (count at 0x4) and the four
 *   records at D_0024D948 are 0xE8 bytes apart. func_140540, func_140240,
 *   func_140348 and func_140438 look up values by slot and kind. func_0B9040
 *   returns a named rectangle and func_0B5D18 initializes the frame.
 *   D_00264470 is the level number. What the four slots hold is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0E0118; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0E0118 */
typedef struct {
    int icon;
    char pad_004[0xC8];
    unsigned char marked;
    char pad_0CD[0x1B];
} MenuItem;

typedef struct {
    char pad_00[0x20];
    int flags;
    char pad_24[0x15];
    unsigned char border;
    char pad_3A[0x1A];
} Frame;

typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

struct Table;

extern int D_00264470;
extern const char D_0025E380[];
extern const char D_0025E388[];
extern const char D_0025E390[];
extern MenuItem D_0024D948;
extern MenuItem D_0024DA30;
extern MenuItem D_0024DB18;
extern MenuItem D_0024DC00;
extern struct Table D_0024DD00;
extern Frame D_0037C170;
extern char D_0037C1C8[];
extern char D_0037C1E8[];
extern char D_0037C208[];
extern char D_0037C228[];

extern int sprintf(char *text, const char *format, ...);
extern void func_0E0110(void);
extern int func_000520(int index);
extern int func_140540(int slot, int kind);
extern int func_140648(int slot, int level);
extern int func_140348(int slot, int kind, int index);
extern int func_140240(int slot, int kind);
extern int func_140438(int slot, int kind);
extern char *func_1439E8(int key);
extern int func_0C4900(struct Table *table, unsigned int row, int value, unsigned int column);
extern int func_0B3678(char *text, int id, char *first, char *second, char *third);
extern int func_0B9040(unsigned int id, Rect *out, float scale);
extern int func_0B2F78(Rect *rect);
extern int func_0B2FA8(Rect *rect);
extern int func_0B2FD8(Rect *rect);
extern int func_0B3090(Rect *rect);
extern void func_0B5D18(Frame *frame, short x, short y, short width, short height, int color);

static __inline__ void FormatLevel(char *text, int slot)
{
    sprintf(text, D_0025E380, func_1439E8(0x1F4), func_140348(slot, 0xFF, -1));
}

static __inline__ void SetRow(int row, char *text)
{
    func_0C4900(&D_0024DD00, row, (int)text, 3);
    func_0C4900(&D_0024DD00, row, func_140240(row, 0xFF), 2);
    func_0C4900(&D_0024DD00, row, func_140438(row, 0xFF), 1);
}

static __inline__ void InitFrame(Frame *frame, Rect *rect, int color)
{
    func_0B5D18(frame, func_0B2F78(rect), func_0B2FA8(rect), func_0B2FD8(rect), func_0B3090(rect), color);
}

void func_0E0118(void)
{
    Rect rect;

    func_0E0110();
    D_0024D948.icon = func_140540(0, 0xFF);
    if (func_140648(0, D_00264470) != 0)
        FormatLevel(D_0037C1C8, 0);
    else
        sprintf(D_0037C1C8, D_0025E388, D_0025E390);
    SetRow(0, D_0037C1C8);
    D_0024DA30.icon = func_140540(1, 0xFF);
    FormatLevel(D_0037C1E8, 1);
    SetRow(1, D_0037C1E8);
    D_0024DA30.marked = func_140648(0, D_00264470) != 0;
    D_0024DB18.icon = func_140540(2, 0xFF);
    FormatLevel(D_0037C208, 2);
    SetRow(2, D_0037C208);
    D_0024DB18.marked = func_140648(1, D_00264470) != 0;
    D_0024DC00.icon = func_140540(3, 0xFF);
    if (D_00264470 == 3 || D_00264470 == 0x16) {
        if (func_000520(6) != 0)
            FormatLevel(D_0037C228, 3);
        else
            func_0B3678(D_0037C228, 0x440, func_1439E8(0x9A), func_1439E8(0xA0), 0);
    } else if (D_00264470 == 6 || D_00264470 == 0x17) {
        if (func_000520(0xF) != 0)
            FormatLevel(D_0037C228, 3);
        else
            func_0B3678(D_0037C228, 0x440, func_1439E8(0x99), func_1439E8(0xA1), 0);
    }
    SetRow(3, D_0037C228);
    D_0024DC00.marked = func_140648(2, D_00264470) != 0;
    func_0B9040(0x137, &rect, 0.0f);
    InitFrame(&D_0037C170, &rect, 0x40602020);
    D_0037C170.border = 0;
    D_0037C170.flags |= 0x800;
}
