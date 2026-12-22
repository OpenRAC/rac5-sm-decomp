/* RAC5 role
 * Symbol: func_0D65A0
 * Name: FillSlotMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills a menu with four rows, one per item slot. Each row gets an
 *   icon in its record, a text with a name and a number, and two more values
 *   for the other columns. Row 0 shows a fixed text when func_12CF70 returns 0
 *   for index 0 in the current level. The last row shows a two part message
 *   instead of the number in levels 3 and 0x16, or 6 and 0x17, when
 *   func_000340 returns 0. Rows 1 to 3 are marked when func_12CF70 is not 0
 *   for index 0 to 2. At the end the frame of the menu is set up from a named
 *   rectangle with a translucent colour.
 * Evidence: The table D_0020DE40 has four rows (count at 0x4) and the four
 *   records at D_0020DA88 are 0xE8 bytes apart. func_12CE68, func_12CB68,
 *   func_12CC70 and func_12CD60 look up values by slot and kind. func_0AF820
 *   returns a named rectangle and func_0AC4F8 initializes the frame.
 *   D_00223780 is the level number. What the four slots hold is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0D65A0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0D65A0 */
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

extern int D_00223780;
extern const char D_0021D680[];
extern const char D_0021D688[];
extern const char D_0021D690[];
extern MenuItem D_0020DA88;
extern MenuItem D_0020DB70;
extern MenuItem D_0020DC58;
extern MenuItem D_0020DD40;
extern struct Table D_0020DE40;
extern Frame D_003362F0;
extern char D_00336348[];
extern char D_00336368[];
extern char D_00336388[];
extern char D_003363A8[];

extern int sprintf(char *text, const char *format, ...);
extern void func_0D6598(void);
extern int func_000340(int index);
extern int func_12CE68(int slot, int kind);
extern int func_12CF70(int slot, int level);
extern int func_12CC70(int slot, int kind, int index);
extern int func_12CB68(int slot, int kind);
extern int func_12CD60(int slot, int kind);
extern char *func_130310(int key);
extern int func_0BAD58(struct Table *table, unsigned int row, int value, unsigned int column);
extern int func_0A9E58(char *text, int id, char *first, char *second, char *third);
extern int func_0AF820(unsigned int id, Rect *out, float scale);
extern int func_0A9798(Rect *rect);
extern int func_0A97C8(Rect *rect);
extern int func_0A97F8(Rect *rect);
extern int func_0A98B0(Rect *rect);
extern void func_0AC4F8(Frame *frame, short x, short y, short width, short height, int color);

static __inline__ void FormatLevel(char *text, int slot)
{
    sprintf(text, D_0021D680, func_130310(0x1F4), func_12CC70(slot, 0xFF, -1));
}

static __inline__ void SetRow(int row, char *text)
{
    func_0BAD58(&D_0020DE40, row, (int)text, 3);
    func_0BAD58(&D_0020DE40, row, func_12CB68(row, 0xFF), 2);
    func_0BAD58(&D_0020DE40, row, func_12CD60(row, 0xFF), 1);
}

static __inline__ void InitFrame(Frame *frame, Rect *rect, int color)
{
    func_0AC4F8(frame, func_0A9798(rect), func_0A97C8(rect), func_0A97F8(rect), func_0A98B0(rect), color);
}

void func_0D65A0(void)
{
    Rect rect;

    func_0D6598();
    D_0020DA88.icon = func_12CE68(0, 0xFF);
    if (func_12CF70(0, D_00223780) != 0)
        FormatLevel(D_00336348, 0);
    else
        sprintf(D_00336348, D_0021D688, D_0021D690);
    SetRow(0, D_00336348);
    D_0020DB70.icon = func_12CE68(1, 0xFF);
    FormatLevel(D_00336368, 1);
    SetRow(1, D_00336368);
    D_0020DB70.marked = func_12CF70(0, D_00223780) != 0;
    D_0020DC58.icon = func_12CE68(2, 0xFF);
    FormatLevel(D_00336388, 2);
    SetRow(2, D_00336388);
    D_0020DC58.marked = func_12CF70(1, D_00223780) != 0;
    D_0020DD40.icon = func_12CE68(3, 0xFF);
    if (D_00223780 == 3 || D_00223780 == 0x16) {
        if (func_000340(6) != 0)
            FormatLevel(D_003363A8, 3);
        else
            func_0A9E58(D_003363A8, 0x440, func_130310(0x9A), func_130310(0xA0), 0);
    } else if (D_00223780 == 6 || D_00223780 == 0x17) {
        if (func_000340(0xF) != 0)
            FormatLevel(D_003363A8, 3);
        else
            func_0A9E58(D_003363A8, 0x440, func_130310(0x99), func_130310(0xA1), 0);
    }
    SetRow(3, D_003363A8);
    D_0020DD40.marked = func_12CF70(2, D_00223780) != 0;
    func_0AF820(0x137, &rect, 0.0f);
    InitFrame(&D_003362F0, &rect, 0x40602020);
    D_003362F0.border = 0;
    D_003362F0.flags |= 0x800;
}
