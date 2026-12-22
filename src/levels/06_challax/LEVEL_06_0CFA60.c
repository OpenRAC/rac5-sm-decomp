/* RAC5 role
 * Symbol: func_0CFA60
 * Name: FillSlotMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills a menu with four rows, one per item slot. Each row gets an
 *   icon in its record, a text with a name and a number, and two more values
 *   for the other columns. Row 0 shows a fixed text when func_125798 returns 0
 *   for index 0 in the current level. The last row shows a two part message
 *   instead of the number in levels 3 and 0x16, or 6 and 0x17, when
 *   func_000520 returns 0. Rows 1 to 3 are marked when func_125798 is not 0
 *   for index 0 to 2. At the end the frame of the menu is set up from a named
 *   rectangle with a translucent colour.
 * Evidence: The table D_001F3D40 has four rows (count at 0x4) and the four
 *   records at D_001F3988 are 0xE8 bytes apart. func_125690, func_125390,
 *   func_125498 and func_125588 look up values by slot and kind. func_0A8ED8
 *   returns a named rectangle and func_0A5BB0 initializes the frame.
 *   D_00209670 is the level number. What the four slots hold is not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0CFA60; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0CFA60 */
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

extern int D_00209670;
extern const char D_00203580[];
extern const char D_00203588[];
extern const char D_00203590[];
extern MenuItem D_001F3988;
extern MenuItem D_001F3A70;
extern MenuItem D_001F3B58;
extern MenuItem D_001F3C40;
extern struct Table D_001F3D40;
extern Frame D_00319C70;
extern char D_00319CC8[];
extern char D_00319CE8[];
extern char D_00319D08[];
extern char D_00319D28[];

extern int sprintf(char *text, const char *format, ...);
extern void func_0CFA58(void);
extern int func_000520(int index);
extern int func_125690(int slot, int kind);
extern int func_125798(int slot, int level);
extern int func_125498(int slot, int kind, int index);
extern int func_125390(int slot, int kind);
extern int func_125588(int slot, int kind);
extern char *func_128B80(int key);
extern int func_0B4310(struct Table *table, unsigned int row, int value, unsigned int column);
extern int func_0A3510(char *text, int id, char *first, char *second, char *third);
extern int func_0A8ED8(unsigned int id, Rect *out, float scale);
extern int func_0A2E50(Rect *rect);
extern int func_0A2E80(Rect *rect);
extern int func_0A2EB0(Rect *rect);
extern int func_0A2F68(Rect *rect);
extern void func_0A5BB0(Frame *frame, short x, short y, short width, short height, int color);

static __inline__ void FormatLevel(char *text, int slot)
{
    sprintf(text, D_00203580, func_128B80(0x1F4), func_125498(slot, 0xFF, -1));
}

static __inline__ void SetRow(int row, char *text)
{
    func_0B4310(&D_001F3D40, row, (int)text, 3);
    func_0B4310(&D_001F3D40, row, func_125390(row, 0xFF), 2);
    func_0B4310(&D_001F3D40, row, func_125588(row, 0xFF), 1);
}

static __inline__ void InitFrame(Frame *frame, Rect *rect, int color)
{
    func_0A5BB0(frame, func_0A2E50(rect), func_0A2E80(rect), func_0A2EB0(rect), func_0A2F68(rect), color);
}

void func_0CFA60(void)
{
    Rect rect;

    func_0CFA58();
    D_001F3988.icon = func_125690(0, 0xFF);
    if (func_125798(0, D_00209670) != 0)
        FormatLevel(D_00319CC8, 0);
    else
        sprintf(D_00319CC8, D_00203588, D_00203590);
    SetRow(0, D_00319CC8);
    D_001F3A70.icon = func_125690(1, 0xFF);
    FormatLevel(D_00319CE8, 1);
    SetRow(1, D_00319CE8);
    D_001F3A70.marked = func_125798(0, D_00209670) != 0;
    D_001F3B58.icon = func_125690(2, 0xFF);
    FormatLevel(D_00319D08, 2);
    SetRow(2, D_00319D08);
    D_001F3B58.marked = func_125798(1, D_00209670) != 0;
    D_001F3C40.icon = func_125690(3, 0xFF);
    if (D_00209670 == 3 || D_00209670 == 0x16) {
        if (func_000520(6) != 0)
            FormatLevel(D_00319D28, 3);
        else
            func_0A3510(D_00319D28, 0x440, func_128B80(0x9A), func_128B80(0xA0), 0);
    } else if (D_00209670 == 6 || D_00209670 == 0x17) {
        if (func_000520(0xF) != 0)
            FormatLevel(D_00319D28, 3);
        else
            func_0A3510(D_00319D28, 0x440, func_128B80(0x99), func_128B80(0xA1), 0);
    }
    SetRow(3, D_00319D28);
    D_001F3C40.marked = func_125798(2, D_00209670) != 0;
    func_0A8ED8(0x137, &rect, 0.0f);
    InitFrame(&D_00319C70, &rect, 0x40602020);
    D_00319C70.border = 0;
    D_00319C70.flags |= 0x800;
}
