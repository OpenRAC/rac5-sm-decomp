/* RAC5 role
 * Symbol: func_0DAA08
 * Name: FillSlotMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills a menu with four rows, one per item slot. Each row gets an
 *   icon in its record, a text with a name and a number, and two more values
 *   for the other columns. Row 0 shows a fixed text when func_13B590 returns 0
 *   for index 0 in the current level. The last row shows a two part message
 *   instead of the number in levels 3 and 0x16, or 6 and 0x17, when
 *   func_0003B8 returns 0. Rows 1 to 3 are marked when func_13B590 is not 0
 *   for index 0 to 2. At the end the frame of the menu is set up from a named
 *   rectangle with a translucent colour.
 * Evidence: The table D_0021E300 has four rows (count at 0x4) and the four
 *   records at D_0021DF48 are 0xE8 bytes apart. func_13B488, func_13B188,
 *   func_13B290 and func_13B380 look up values by slot and kind. func_0B3958
 *   returns a named rectangle and func_0B0630 initializes the frame.
 *   D_00234170 is the level number. What the four slots hold is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0DAA08; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0DAA08 */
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

extern int D_00234170;
extern const char D_0022E080[];
extern const char D_0022E088[];
extern const char D_0022E090[];
extern MenuItem D_0021DF48;
extern MenuItem D_0021E030;
extern MenuItem D_0021E118;
extern MenuItem D_0021E200;
extern struct Table D_0021E300;
extern Frame D_003476F0;
extern char D_00347748[];
extern char D_00347768[];
extern char D_00347788[];
extern char D_003477A8[];

extern int sprintf(char *text, const char *format, ...);
extern void func_0DAA00(void);
extern int func_0003B8(int index);
extern int func_13B488(int slot, int kind);
extern int func_13B590(int slot, int level);
extern int func_13B290(int slot, int kind, int index);
extern int func_13B188(int slot, int kind);
extern int func_13B380(int slot, int kind);
extern char *func_13E930(int key);
extern int func_0BF1F0(struct Table *table, unsigned int row, int value, unsigned int column);
extern int func_0ADF90(char *text, int id, char *first, char *second, char *third);
extern int func_0B3958(unsigned int id, Rect *out, float scale);
extern int func_0AD890(Rect *rect);
extern int func_0AD8C0(Rect *rect);
extern int func_0AD8F0(Rect *rect);
extern int func_0AD9A8(Rect *rect);
extern void func_0B0630(Frame *frame, short x, short y, short width, short height, int color);

static __inline__ void FormatLevel(char *text, int slot)
{
    sprintf(text, D_0022E080, func_13E930(0x1F4), func_13B290(slot, 0xFF, -1));
}

static __inline__ void SetRow(int row, char *text)
{
    func_0BF1F0(&D_0021E300, row, (int)text, 3);
    func_0BF1F0(&D_0021E300, row, func_13B188(row, 0xFF), 2);
    func_0BF1F0(&D_0021E300, row, func_13B380(row, 0xFF), 1);
}

static __inline__ void InitFrame(Frame *frame, Rect *rect, int color)
{
    func_0B0630(frame, func_0AD890(rect), func_0AD8C0(rect), func_0AD8F0(rect), func_0AD9A8(rect), color);
}

void func_0DAA08(void)
{
    Rect rect;

    func_0DAA00();
    D_0021DF48.icon = func_13B488(0, 0xFF);
    if (func_13B590(0, D_00234170) != 0)
        FormatLevel(D_00347748, 0);
    else
        sprintf(D_00347748, D_0022E088, D_0022E090);
    SetRow(0, D_00347748);
    D_0021E030.icon = func_13B488(1, 0xFF);
    FormatLevel(D_00347768, 1);
    SetRow(1, D_00347768);
    D_0021E030.marked = func_13B590(0, D_00234170) != 0;
    D_0021E118.icon = func_13B488(2, 0xFF);
    FormatLevel(D_00347788, 2);
    SetRow(2, D_00347788);
    D_0021E118.marked = func_13B590(1, D_00234170) != 0;
    D_0021E200.icon = func_13B488(3, 0xFF);
    if (D_00234170 == 3 || D_00234170 == 0x16) {
        if (func_0003B8(6) != 0)
            FormatLevel(D_003477A8, 3);
        else
            func_0ADF90(D_003477A8, 0x440, func_13E930(0x9A), func_13E930(0xA0), 0);
    } else if (D_00234170 == 6 || D_00234170 == 0x17) {
        if (func_0003B8(0xF) != 0)
            FormatLevel(D_003477A8, 3);
        else
            func_0ADF90(D_003477A8, 0x440, func_13E930(0x99), func_13E930(0xA1), 0);
    }
    SetRow(3, D_003477A8);
    D_0021E200.marked = func_13B590(2, D_00234170) != 0;
    func_0B3958(0x137, &rect, 0.0f);
    InitFrame(&D_003476F0, &rect, 0x40602020);
    D_003476F0.border = 0;
    D_003476F0.flags |= 0x800;
}
