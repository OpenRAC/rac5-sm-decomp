/* RAC5 role
 * Symbol: func_0AED88
 * Name: FillSlotMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills a menu with four rows, one per item slot. Each row gets an
 *   icon in its record, a text with a name and a number, and two more values
 *   for the other columns. Row 0 shows a fixed text when func_0E1258 returns 0
 *   for index 0 in the current level. The last row shows a two part message
 *   instead of the number in levels 3 and 0x16, or 6 and 0x17, when
 *   func_000340 returns 0. Rows 1 to 3 are marked when func_0E1258 is not 0
 *   for index 0 to 2. At the end the frame of the menu is set up from a named
 *   rectangle with a translucent colour.
 * Evidence: The table D_001153D0 has four rows (count at 0x4) and the four
 *   records at D_00115018 are 0xE8 bytes apart. func_0E1150, func_0E0E50,
 *   func_0E0F58 and func_0E1048 look up values by slot and kind. func_0874F0
 *   returns a named rectangle and func_0841C8 initializes the frame.
 *   D_00131510 is the level number. What the four slots hold is not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0AED88; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0AED88 */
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

extern int D_00131510;
extern const char D_0012A640[];
extern const char D_0012A648[];
extern const char D_0012A650[];
extern MenuItem D_00115018;
extern MenuItem D_00115100;
extern MenuItem D_001151E8;
extern MenuItem D_001152D0;
extern struct Table D_001153D0;
extern Frame D_0019E7B0;
extern char D_0019E808[];
extern char D_0019E828[];
extern char D_0019E848[];
extern char D_0019E868[];

extern int sprintf(char *text, const char *format, ...);
extern void func_0AED80(void);
extern int func_000340(int index);
extern int func_0E1150(int slot, int kind);
extern int func_0E1258(int slot, int level);
extern int func_0E0F58(int slot, int kind, int index);
extern int func_0E0E50(int slot, int kind);
extern int func_0E1048(int slot, int kind);
extern char *func_0E2118(int key);
extern int func_092F90(struct Table *table, unsigned int row, int value, unsigned int column);
extern int func_081AF8(char *text, int id, char *first, char *second, char *third);
extern int func_0874F0(unsigned int id, Rect *out, float scale);
extern int func_081408(Rect *rect);
extern int func_081438(Rect *rect);
extern int func_081468(Rect *rect);
extern int func_081520(Rect *rect);
extern void func_0841C8(Frame *frame, short x, short y, short width, short height, int color);

static __inline__ void FormatLevel(char *text, int slot)
{
    sprintf(text, D_0012A640, func_0E2118(0x1F4), func_0E0F58(slot, 0xFF, -1));
}

static __inline__ void SetRow(int row, char *text)
{
    func_092F90(&D_001153D0, row, (int)text, 3);
    func_092F90(&D_001153D0, row, func_0E0E50(row, 0xFF), 2);
    func_092F90(&D_001153D0, row, func_0E1048(row, 0xFF), 1);
}

static __inline__ void InitFrame(Frame *frame, Rect *rect, int color)
{
    func_0841C8(frame, func_081408(rect), func_081438(rect), func_081468(rect), func_081520(rect), color);
}

void func_0AED88(void)
{
    Rect rect;

    func_0AED80();
    D_00115018.icon = func_0E1150(0, 0xFF);
    if (func_0E1258(0, D_00131510) != 0)
        FormatLevel(D_0019E808, 0);
    else
        sprintf(D_0019E808, D_0012A648, D_0012A650);
    SetRow(0, D_0019E808);
    D_00115100.icon = func_0E1150(1, 0xFF);
    FormatLevel(D_0019E828, 1);
    SetRow(1, D_0019E828);
    D_00115100.marked = func_0E1258(0, D_00131510) != 0;
    D_001151E8.icon = func_0E1150(2, 0xFF);
    FormatLevel(D_0019E848, 2);
    SetRow(2, D_0019E848);
    D_001151E8.marked = func_0E1258(1, D_00131510) != 0;
    D_001152D0.icon = func_0E1150(3, 0xFF);
    if (D_00131510 == 3 || D_00131510 == 0x16) {
        if (func_000340(6) != 0)
            FormatLevel(D_0019E868, 3);
        else
            func_081AF8(D_0019E868, 0x440, func_0E2118(0x9A), func_0E2118(0xA0), 0);
    } else if (D_00131510 == 6 || D_00131510 == 0x17) {
        if (func_000340(0xF) != 0)
            FormatLevel(D_0019E868, 3);
        else
            func_081AF8(D_0019E868, 0x440, func_0E2118(0x99), func_0E2118(0xA1), 0);
    }
    SetRow(3, D_0019E868);
    D_001152D0.marked = func_0E1258(2, D_00131510) != 0;
    func_0874F0(0x137, &rect, 0.0f);
    InitFrame(&D_0019E7B0, &rect, 0x40602020);
    D_0019E7B0.border = 0;
    D_0019E7B0.flags |= 0x800;
}
