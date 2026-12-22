/* RAC5 role
 * Symbol: func_0C36A0
 * Name: FillSlotMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills a menu with four rows, one per item slot. Each row gets an
 *   icon in its record, a text with a name and a number, and two more values
 *   for the other columns. Row 0 shows a fixed text when func_105EC0 returns 0
 *   for index 0 in the current level. The last row shows a two part message
 *   instead of the number in levels 3 and 0x16, or 6 and 0x17, when
 *   func_0003B8 returns 0. Rows 1 to 3 are marked when func_105EC0 is not 0
 *   for index 0 to 2. At the end the frame of the menu is set up from a named
 *   rectangle with a translucent colour.
 * Evidence: The table D_001641C0 has four rows (count at 0x4) and the four
 *   records at D_00163E08 are 0xE8 bytes apart. func_105D18, func_105A18,
 *   func_105B20 and func_105C10 look up values by slot and kind. func_09CD18
 *   returns a named rectangle and func_0999F0 initializes the frame.
 *   D_00177C70 is the level number. What the four slots hold is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0C36A0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0C36A0 */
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

extern int D_00177C70;
extern const char D_00171B80[];
extern const char D_00171B88[];
extern const char D_00171B90[];
extern MenuItem D_00163E08;
extern MenuItem D_00163EF0;
extern MenuItem D_00163FD8;
extern MenuItem D_001640C0;
extern struct Table D_001641C0;
extern Frame D_00282AB0;
extern char D_00282B08[];
extern char D_00282B28[];
extern char D_00282B48[];
extern char D_00282B68[];

extern int sprintf(char *text, const char *format, ...);
extern void func_0C3698(void);
extern int func_0003B8(int index);
extern int func_105D18(int slot, int kind);
extern int func_105EC0(int slot, int level);
extern int func_105B20(int slot, int kind, int index);
extern int func_105A18(int slot, int kind);
extern int func_105C10(int slot, int kind);
extern char *func_109980(int key);
extern int func_0A7EB8(struct Table *table, unsigned int row, int value, unsigned int column);
extern int func_097350(char *text, int id, char *first, char *second, char *third);
extern int func_09CD18(unsigned int id, Rect *out, float scale);
extern int func_096C90(Rect *rect);
extern int func_096CC0(Rect *rect);
extern int func_096CF0(Rect *rect);
extern int func_096DA8(Rect *rect);
extern void func_0999F0(Frame *frame, short x, short y, short width, short height, int color);

static __inline__ void FormatLevel(char *text, int slot)
{
    sprintf(text, D_00171B80, func_109980(0x1F4), func_105B20(slot, 0xFF, -1));
}

static __inline__ void SetRow(int row, char *text)
{
    func_0A7EB8(&D_001641C0, row, (int)text, 3);
    func_0A7EB8(&D_001641C0, row, func_105A18(row, 0xFF), 2);
    func_0A7EB8(&D_001641C0, row, func_105C10(row, 0xFF), 1);
}

static __inline__ void InitFrame(Frame *frame, Rect *rect, int color)
{
    func_0999F0(frame, func_096C90(rect), func_096CC0(rect), func_096CF0(rect), func_096DA8(rect), color);
}

void func_0C36A0(void)
{
    Rect rect;

    func_0C3698();
    D_00163E08.icon = func_105D18(0, 0xFF);
    if (func_105EC0(0, D_00177C70) != 0)
        FormatLevel(D_00282B08, 0);
    else
        sprintf(D_00282B08, D_00171B88, D_00171B90);
    SetRow(0, D_00282B08);
    D_00163EF0.icon = func_105D18(1, 0xFF);
    FormatLevel(D_00282B28, 1);
    SetRow(1, D_00282B28);
    D_00163EF0.marked = func_105EC0(0, D_00177C70) != 0;
    D_00163FD8.icon = func_105D18(2, 0xFF);
    FormatLevel(D_00282B48, 2);
    SetRow(2, D_00282B48);
    D_00163FD8.marked = func_105EC0(1, D_00177C70) != 0;
    D_001640C0.icon = func_105D18(3, 0xFF);
    if (D_00177C70 == 3 || D_00177C70 == 0x16) {
        if (func_0003B8(6) != 0)
            FormatLevel(D_00282B68, 3);
        else
            func_097350(D_00282B68, 0x440, func_109980(0x9A), func_109980(0xA0), 0);
    } else if (D_00177C70 == 6 || D_00177C70 == 0x17) {
        if (func_0003B8(0xF) != 0)
            FormatLevel(D_00282B68, 3);
        else
            func_097350(D_00282B68, 0x440, func_109980(0x99), func_109980(0xA1), 0);
    }
    SetRow(3, D_00282B68);
    D_001640C0.marked = func_105EC0(2, D_00177C70) != 0;
    func_09CD18(0x137, &rect, 0.0f);
    InitFrame(&D_00282AB0, &rect, 0x40602020);
    D_00282AB0.border = 0;
    D_00282AB0.flags |= 0x800;
}
