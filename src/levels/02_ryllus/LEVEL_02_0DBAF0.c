/* RAC5 role
 * Symbol: func_0DBAF0
 * Name: FillSlotMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills a menu with four rows, one per item slot. Each row gets an
 *   icon in its record, a text with a name and a number, and two more values
 *   for the other columns. Row 0 shows a fixed text when func_1354C0 returns 0
 *   for index 0 in the current level. The last row shows a two part message
 *   instead of the number in levels 3 and 0x16, or 6 and 0x17, when
 *   func_000520 returns 0. Rows 1 to 3 are marked when func_1354C0 is not 0
 *   for index 0 to 2. At the end the frame of the menu is set up from a named
 *   rectangle with a translucent colour.
 * Evidence: The table D_00219E00 has four rows (count at 0x4) and the four
 *   records at D_00219A48 are 0xE8 bytes apart. func_1353B8, func_1350B8,
 *   func_1351C0 and func_1352B0 look up values by slot and kind. func_0B5018
 *   returns a named rectangle and func_0B1CF0 initializes the frame.
 *   D_0022F770 is the level number. What the four slots hold is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0DBAF0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0DBAF0 */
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

extern int D_0022F770;
extern const char D_00229680[];
extern const char D_00229688[];
extern const char D_00229690[];
extern MenuItem D_00219A48;
extern MenuItem D_00219B30;
extern MenuItem D_00219C18;
extern MenuItem D_00219D00;
extern struct Table D_00219E00;
extern Frame D_003443F0;
extern char D_00344448[];
extern char D_00344468[];
extern char D_00344488[];
extern char D_003444A8[];

extern int sprintf(char *text, const char *format, ...);
extern void func_0DBAE8(void);
extern int func_000520(int index);
extern int func_1353B8(int slot, int kind);
extern int func_1354C0(int slot, int level);
extern int func_1351C0(int slot, int kind, int index);
extern int func_1350B8(int slot, int kind);
extern int func_1352B0(int slot, int kind);
extern char *func_138860(int key);
extern int func_0C0320(struct Table *table, unsigned int row, int value, unsigned int column);
extern int func_0AF650(char *text, int id, char *first, char *second, char *third);
extern int func_0B5018(unsigned int id, Rect *out, float scale);
extern int func_0AEF90(Rect *rect);
extern int func_0AEFC0(Rect *rect);
extern int func_0AEFF0(Rect *rect);
extern int func_0AF0A8(Rect *rect);
extern void func_0B1CF0(Frame *frame, short x, short y, short width, short height, int color);

static __inline__ void FormatLevel(char *text, int slot)
{
    sprintf(text, D_00229680, func_138860(0x1F4), func_1351C0(slot, 0xFF, -1));
}

static __inline__ void SetRow(int row, char *text)
{
    func_0C0320(&D_00219E00, row, (int)text, 3);
    func_0C0320(&D_00219E00, row, func_1350B8(row, 0xFF), 2);
    func_0C0320(&D_00219E00, row, func_1352B0(row, 0xFF), 1);
}

static __inline__ void InitFrame(Frame *frame, Rect *rect, int color)
{
    func_0B1CF0(frame, func_0AEF90(rect), func_0AEFC0(rect), func_0AEFF0(rect), func_0AF0A8(rect), color);
}

void func_0DBAF0(void)
{
    Rect rect;

    func_0DBAE8();
    D_00219A48.icon = func_1353B8(0, 0xFF);
    if (func_1354C0(0, D_0022F770) != 0)
        FormatLevel(D_00344448, 0);
    else
        sprintf(D_00344448, D_00229688, D_00229690);
    SetRow(0, D_00344448);
    D_00219B30.icon = func_1353B8(1, 0xFF);
    FormatLevel(D_00344468, 1);
    SetRow(1, D_00344468);
    D_00219B30.marked = func_1354C0(0, D_0022F770) != 0;
    D_00219C18.icon = func_1353B8(2, 0xFF);
    FormatLevel(D_00344488, 2);
    SetRow(2, D_00344488);
    D_00219C18.marked = func_1354C0(1, D_0022F770) != 0;
    D_00219D00.icon = func_1353B8(3, 0xFF);
    if (D_0022F770 == 3 || D_0022F770 == 0x16) {
        if (func_000520(6) != 0)
            FormatLevel(D_003444A8, 3);
        else
            func_0AF650(D_003444A8, 0x440, func_138860(0x9A), func_138860(0xA0), 0);
    } else if (D_0022F770 == 6 || D_0022F770 == 0x17) {
        if (func_000520(0xF) != 0)
            FormatLevel(D_003444A8, 3);
        else
            func_0AF650(D_003444A8, 0x440, func_138860(0x99), func_138860(0xA1), 0);
    }
    SetRow(3, D_003444A8);
    D_00219D00.marked = func_1354C0(2, D_0022F770) != 0;
    func_0B5018(0x137, &rect, 0.0f);
    InitFrame(&D_003443F0, &rect, 0x40602020);
    D_003443F0.border = 0;
    D_003443F0.flags |= 0x800;
}
