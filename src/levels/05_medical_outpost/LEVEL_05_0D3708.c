/* RAC5 role
 * Symbol: func_0D3708
 * Name: FillSlotMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills a menu with four rows, one per item slot. Each row gets an
 *   icon in its record, a text with a name and a number, and two more values
 *   for the other columns. Row 0 shows a fixed text when func_12AA88 returns 0
 *   for index 0 in the current level. The last row shows a two part message
 *   instead of the number in levels 3 and 0x16, or 6 and 0x17, when
 *   func_000520 returns 0. Rows 1 to 3 are marked when func_12AA88 is not 0
 *   for index 0 to 2. At the end the frame of the menu is set up from a named
 *   rectangle with a translucent colour.
 * Evidence: The table D_001F41C0 has four rows (count at 0x4) and the four
 *   records at D_001F3E08 are 0xE8 bytes apart. func_12A980, func_12A680,
 *   func_12A788 and func_12A878 look up values by slot and kind. func_0ACCC8
 *   returns a named rectangle and func_0A99A0 initializes the frame.
 *   D_002096F0 is the level number. What the four slots hold is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0D3708; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0D3708 */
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

extern int D_002096F0;
extern const char D_00203600[];
extern const char D_00203608[];
extern const char D_00203610[];
extern MenuItem D_001F3E08;
extern MenuItem D_001F3EF0;
extern MenuItem D_001F3FD8;
extern MenuItem D_001F40C0;
extern struct Table D_001F41C0;
extern Frame D_00318DB0;
extern char D_00318E08[];
extern char D_00318E28[];
extern char D_00318E48[];
extern char D_00318E68[];

extern int sprintf(char *text, const char *format, ...);
extern void func_0D3700(void);
extern int func_000520(int index);
extern int func_12A980(int slot, int kind);
extern int func_12AA88(int slot, int level);
extern int func_12A788(int slot, int kind, int index);
extern int func_12A680(int slot, int kind);
extern int func_12A878(int slot, int kind);
extern char *func_12DE28(int key);
extern int func_0B7FB8(struct Table *table, unsigned int row, int value, unsigned int column);
extern int func_0A7300(char *text, int id, char *first, char *second, char *third);
extern int func_0ACCC8(unsigned int id, Rect *out, float scale);
extern int func_0A6C40(Rect *rect);
extern int func_0A6C70(Rect *rect);
extern int func_0A6CA0(Rect *rect);
extern int func_0A6D58(Rect *rect);
extern void func_0A99A0(Frame *frame, short x, short y, short width, short height, int color);

static __inline__ void FormatLevel(char *text, int slot)
{
    sprintf(text, D_00203600, func_12DE28(0x1F4), func_12A788(slot, 0xFF, -1));
}

static __inline__ void SetRow(int row, char *text)
{
    func_0B7FB8(&D_001F41C0, row, (int)text, 3);
    func_0B7FB8(&D_001F41C0, row, func_12A680(row, 0xFF), 2);
    func_0B7FB8(&D_001F41C0, row, func_12A878(row, 0xFF), 1);
}

static __inline__ void InitFrame(Frame *frame, Rect *rect, int color)
{
    func_0A99A0(frame, func_0A6C40(rect), func_0A6C70(rect), func_0A6CA0(rect), func_0A6D58(rect), color);
}

void func_0D3708(void)
{
    Rect rect;

    func_0D3700();
    D_001F3E08.icon = func_12A980(0, 0xFF);
    if (func_12AA88(0, D_002096F0) != 0)
        FormatLevel(D_00318E08, 0);
    else
        sprintf(D_00318E08, D_00203608, D_00203610);
    SetRow(0, D_00318E08);
    D_001F3EF0.icon = func_12A980(1, 0xFF);
    FormatLevel(D_00318E28, 1);
    SetRow(1, D_00318E28);
    D_001F3EF0.marked = func_12AA88(0, D_002096F0) != 0;
    D_001F3FD8.icon = func_12A980(2, 0xFF);
    FormatLevel(D_00318E48, 2);
    SetRow(2, D_00318E48);
    D_001F3FD8.marked = func_12AA88(1, D_002096F0) != 0;
    D_001F40C0.icon = func_12A980(3, 0xFF);
    if (D_002096F0 == 3 || D_002096F0 == 0x16) {
        if (func_000520(6) != 0)
            FormatLevel(D_00318E68, 3);
        else
            func_0A7300(D_00318E68, 0x440, func_12DE28(0x9A), func_12DE28(0xA0), 0);
    } else if (D_002096F0 == 6 || D_002096F0 == 0x17) {
        if (func_000520(0xF) != 0)
            FormatLevel(D_00318E68, 3);
        else
            func_0A7300(D_00318E68, 0x440, func_12DE28(0x99), func_12DE28(0xA1), 0);
    }
    SetRow(3, D_00318E68);
    D_001F40C0.marked = func_12AA88(2, D_002096F0) != 0;
    func_0ACCC8(0x137, &rect, 0.0f);
    InitFrame(&D_00318DB0, &rect, 0x40602020);
    D_00318DB0.border = 0;
    D_00318DB0.flags |= 0x800;
}
