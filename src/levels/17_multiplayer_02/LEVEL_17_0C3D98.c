/* RAC5 role
 * Symbol: func_0C3D98
 * Name: FillSlotMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills a menu with four rows, one per item slot. Each row gets an
 *   icon in its record, a text with a name and a number, and two more values
 *   for the other columns. Row 0 shows a fixed text when func_10B4C8 returns 0
 *   for index 0 in the current level. The last row shows a two part message
 *   instead of the number in levels 3 and 0x16, or 6 and 0x17, when
 *   func_000340 returns 0. Rows 1 to 3 are marked when func_10B4C8 is not 0
 *   for index 0 to 2. At the end the frame of the menu is set up from a named
 *   rectangle with a translucent colour.
 * Evidence: The table D_001A62F0 has four rows (count at 0x4) and the four
 *   records at D_001A5F38 are 0xE8 bytes apart. func_10B3C0, func_10B0C0,
 *   func_10B1C8 and func_10B2B8 look up values by slot and kind. func_09C2F0
 *   returns a named rectangle and func_098FC8 initializes the frame.
 *   D_001C3920 is the level number. What the four slots hold is not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0C3D98; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0C3D98 */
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

extern int D_001C3920;
extern const char D_001BCA40[];
extern const char D_001BCA48[];
extern const char D_001BCA50[];
extern MenuItem D_001A5F38;
extern MenuItem D_001A6020;
extern MenuItem D_001A6108;
extern MenuItem D_001A61F0;
extern struct Table D_001A62F0;
extern Frame D_0026C270;
extern char D_0026C2C8[];
extern char D_0026C2E8[];
extern char D_0026C308[];
extern char D_0026C328[];

extern int sprintf(char *text, const char *format, ...);
extern void func_0C3D90(void);
extern int func_000340(int index);
extern int func_10B3C0(int slot, int kind);
extern int func_10B4C8(int slot, int level);
extern int func_10B1C8(int slot, int kind, int index);
extern int func_10B0C0(int slot, int kind);
extern int func_10B2B8(int slot, int kind);
extern char *func_10E8A8(int key);
extern int func_0A7FA0(struct Table *table, unsigned int row, int value, unsigned int column);
extern int func_0968F8(char *text, int id, char *first, char *second, char *third);
extern int func_09C2F0(unsigned int id, Rect *out, float scale);
extern int func_096208(Rect *rect);
extern int func_096238(Rect *rect);
extern int func_096268(Rect *rect);
extern int func_096320(Rect *rect);
extern void func_098FC8(Frame *frame, short x, short y, short width, short height, int color);

static __inline__ void FormatLevel(char *text, int slot)
{
    sprintf(text, D_001BCA40, func_10E8A8(0x1F4), func_10B1C8(slot, 0xFF, -1));
}

static __inline__ void SetRow(int row, char *text)
{
    func_0A7FA0(&D_001A62F0, row, (int)text, 3);
    func_0A7FA0(&D_001A62F0, row, func_10B0C0(row, 0xFF), 2);
    func_0A7FA0(&D_001A62F0, row, func_10B2B8(row, 0xFF), 1);
}

static __inline__ void InitFrame(Frame *frame, Rect *rect, int color)
{
    func_098FC8(frame, func_096208(rect), func_096238(rect), func_096268(rect), func_096320(rect), color);
}

void func_0C3D98(void)
{
    Rect rect;

    func_0C3D90();
    D_001A5F38.icon = func_10B3C0(0, 0xFF);
    if (func_10B4C8(0, D_001C3920) != 0)
        FormatLevel(D_0026C2C8, 0);
    else
        sprintf(D_0026C2C8, D_001BCA48, D_001BCA50);
    SetRow(0, D_0026C2C8);
    D_001A6020.icon = func_10B3C0(1, 0xFF);
    FormatLevel(D_0026C2E8, 1);
    SetRow(1, D_0026C2E8);
    D_001A6020.marked = func_10B4C8(0, D_001C3920) != 0;
    D_001A6108.icon = func_10B3C0(2, 0xFF);
    FormatLevel(D_0026C308, 2);
    SetRow(2, D_0026C308);
    D_001A6108.marked = func_10B4C8(1, D_001C3920) != 0;
    D_001A61F0.icon = func_10B3C0(3, 0xFF);
    if (D_001C3920 == 3 || D_001C3920 == 0x16) {
        if (func_000340(6) != 0)
            FormatLevel(D_0026C328, 3);
        else
            func_0968F8(D_0026C328, 0x440, func_10E8A8(0x9A), func_10E8A8(0xA0), 0);
    } else if (D_001C3920 == 6 || D_001C3920 == 0x17) {
        if (func_000340(0xF) != 0)
            FormatLevel(D_0026C328, 3);
        else
            func_0968F8(D_0026C328, 0x440, func_10E8A8(0x99), func_10E8A8(0xA1), 0);
    }
    SetRow(3, D_0026C328);
    D_001A61F0.marked = func_10B4C8(2, D_001C3920) != 0;
    func_09C2F0(0x137, &rect, 0.0f);
    InitFrame(&D_0026C270, &rect, 0x40602020);
    D_0026C270.border = 0;
    D_0026C270.flags |= 0x800;
}
