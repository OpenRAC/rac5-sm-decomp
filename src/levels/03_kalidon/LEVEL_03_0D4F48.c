/* RAC5 role
 * Symbol: func_0D4F48
 * Name: FillSlotMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills a menu with four rows, one per item slot. Each row gets an
 *   icon in its record, a text with a name and a number, and two more values
 *   for the other columns. Row 0 shows a fixed text when func_12D4D8 returns 0
 *   for index 0 in the current level. The last row shows a two part message
 *   instead of the number in levels 3 and 0x16, or 6 and 0x17, when
 *   func_000520 returns 0. Rows 1 to 3 are marked when func_12D4D8 is not 0
 *   for index 0 to 2. At the end the frame of the menu is set up from a named
 *   rectangle with a translucent colour.
 * Evidence: The table D_0021D4C0 has four rows (count at 0x4) and the four
 *   records at D_0021D108 are 0xE8 bytes apart. func_12D330, func_12D030,
 *   func_12D138 and func_12D228 look up values by slot and kind. func_0AE488
 *   returns a named rectangle and func_0AB160 initializes the frame.
 *   D_002336F0 is the level number. What the four slots hold is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0D4F48; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0D4F48 */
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

extern int D_002336F0;
extern const char D_0022D600[];
extern const char D_0022D608[];
extern const char D_0022D610[];
extern MenuItem D_0021D108;
extern MenuItem D_0021D1F0;
extern MenuItem D_0021D2D8;
extern MenuItem D_0021D3C0;
extern struct Table D_0021D4C0;
extern Frame D_00347D70;
extern char D_00347DC8[];
extern char D_00347DE8[];
extern char D_00347E08[];
extern char D_00347E28[];

extern int sprintf(char *text, const char *format, ...);
extern void func_0D4F40(void);
extern int func_000520(int index);
extern int func_12D330(int slot, int kind);
extern int func_12D4D8(int slot, int level);
extern int func_12D138(int slot, int kind, int index);
extern int func_12D030(int slot, int kind);
extern int func_12D228(int slot, int kind);
extern char *func_130878(int key);
extern int func_0B97F8(struct Table *table, unsigned int row, int value, unsigned int column);
extern int func_0A8AC0(char *text, int id, char *first, char *second, char *third);
extern int func_0AE488(unsigned int id, Rect *out, float scale);
extern int func_0A8400(Rect *rect);
extern int func_0A8430(Rect *rect);
extern int func_0A8460(Rect *rect);
extern int func_0A8518(Rect *rect);
extern void func_0AB160(Frame *frame, short x, short y, short width, short height, int color);

static __inline__ void FormatLevel(char *text, int slot)
{
    sprintf(text, D_0022D600, func_130878(0x1F4), func_12D138(slot, 0xFF, -1));
}

static __inline__ void SetRow(int row, char *text)
{
    func_0B97F8(&D_0021D4C0, row, (int)text, 3);
    func_0B97F8(&D_0021D4C0, row, func_12D030(row, 0xFF), 2);
    func_0B97F8(&D_0021D4C0, row, func_12D228(row, 0xFF), 1);
}

static __inline__ void InitFrame(Frame *frame, Rect *rect, int color)
{
    func_0AB160(frame, func_0A8400(rect), func_0A8430(rect), func_0A8460(rect), func_0A8518(rect), color);
}

void func_0D4F48(void)
{
    Rect rect;

    func_0D4F40();
    D_0021D108.icon = func_12D330(0, 0xFF);
    if (func_12D4D8(0, D_002336F0) != 0)
        FormatLevel(D_00347DC8, 0);
    else
        sprintf(D_00347DC8, D_0022D608, D_0022D610);
    SetRow(0, D_00347DC8);
    D_0021D1F0.icon = func_12D330(1, 0xFF);
    FormatLevel(D_00347DE8, 1);
    SetRow(1, D_00347DE8);
    D_0021D1F0.marked = func_12D4D8(0, D_002336F0) != 0;
    D_0021D2D8.icon = func_12D330(2, 0xFF);
    FormatLevel(D_00347E08, 2);
    SetRow(2, D_00347E08);
    D_0021D2D8.marked = func_12D4D8(1, D_002336F0) != 0;
    D_0021D3C0.icon = func_12D330(3, 0xFF);
    if (D_002336F0 == 3 || D_002336F0 == 0x16) {
        if (func_000520(6) != 0)
            FormatLevel(D_00347E28, 3);
        else
            func_0A8AC0(D_00347E28, 0x440, func_130878(0x9A), func_130878(0xA0), 0);
    } else if (D_002336F0 == 6 || D_002336F0 == 0x17) {
        if (func_000520(0xF) != 0)
            FormatLevel(D_00347E28, 3);
        else
            func_0A8AC0(D_00347E28, 0x440, func_130878(0x99), func_130878(0xA1), 0);
    }
    SetRow(3, D_00347E28);
    D_0021D3C0.marked = func_12D4D8(2, D_002336F0) != 0;
    func_0AE488(0x137, &rect, 0.0f);
    InitFrame(&D_00347D70, &rect, 0x40602020);
    D_00347D70.border = 0;
    D_00347D70.flags |= 0x800;
}
