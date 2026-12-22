/* RAC5 role
 * Symbol: func_0CBF90
 * Name: FillSlotMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills a menu with four rows, one per item slot. Each row gets an
 *   icon in its record, a text with a name and a number, and two more values
 *   for the other columns. Row 0 shows a fixed text when func_120168 returns 0
 *   for index 0 in the current level. The last row shows a two part message
 *   instead of the number in levels 3 and 0x16, or 6 and 0x17, when
 *   func_000520 returns 0. Rows 1 to 3 are marked when func_120168 is not 0
 *   for index 0 to 2. At the end the frame of the menu is set up from a named
 *   rectangle with a translucent colour.
 * Evidence: The table D_001D8240 has four rows (count at 0x4) and the four
 *   records at D_001D7E88 are 0xE8 bytes apart. func_11FFC0, func_11FCC0,
 *   func_11FDC8 and func_11FEB8 look up values by slot and kind. func_0A5478
 *   returns a named rectangle and func_0A2150 initializes the frame.
 *   D_001ED970 is the level number. What the four slots hold is not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0CBF90; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0CBF90 */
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

extern int D_001ED970;
extern const char D_001E7880[];
extern const char D_001E7888[];
extern const char D_001E7890[];
extern MenuItem D_001D7E88;
extern MenuItem D_001D7F70;
extern MenuItem D_001D8058;
extern MenuItem D_001D8140;
extern struct Table D_001D8240;
extern Frame D_002FE330;
extern char D_002FE388[];
extern char D_002FE3A8[];
extern char D_002FE3C8[];
extern char D_002FE3E8[];

extern int sprintf(char *text, const char *format, ...);
extern void func_0CBF88(void);
extern int func_000520(int index);
extern int func_11FFC0(int slot, int kind);
extern int func_120168(int slot, int level);
extern int func_11FDC8(int slot, int kind, int index);
extern int func_11FCC0(int slot, int kind);
extern int func_11FEB8(int slot, int kind);
extern char *func_123C28(int key);
extern int func_0B07A8(struct Table *table, unsigned int row, int value, unsigned int column);
extern int func_09FAB0(char *text, int id, char *first, char *second, char *third);
extern int func_0A5478(unsigned int id, Rect *out, float scale);
extern int func_09F3F0(Rect *rect);
extern int func_09F420(Rect *rect);
extern int func_09F450(Rect *rect);
extern int func_09F508(Rect *rect);
extern void func_0A2150(Frame *frame, short x, short y, short width, short height, int color);

static __inline__ void FormatLevel(char *text, int slot)
{
    sprintf(text, D_001E7880, func_123C28(0x1F4), func_11FDC8(slot, 0xFF, -1));
}

static __inline__ void SetRow(int row, char *text)
{
    func_0B07A8(&D_001D8240, row, (int)text, 3);
    func_0B07A8(&D_001D8240, row, func_11FCC0(row, 0xFF), 2);
    func_0B07A8(&D_001D8240, row, func_11FEB8(row, 0xFF), 1);
}

static __inline__ void InitFrame(Frame *frame, Rect *rect, int color)
{
    func_0A2150(frame, func_09F3F0(rect), func_09F420(rect), func_09F450(rect), func_09F508(rect), color);
}

void func_0CBF90(void)
{
    Rect rect;

    func_0CBF88();
    D_001D7E88.icon = func_11FFC0(0, 0xFF);
    if (func_120168(0, D_001ED970) != 0)
        FormatLevel(D_002FE388, 0);
    else
        sprintf(D_002FE388, D_001E7888, D_001E7890);
    SetRow(0, D_002FE388);
    D_001D7F70.icon = func_11FFC0(1, 0xFF);
    FormatLevel(D_002FE3A8, 1);
    SetRow(1, D_002FE3A8);
    D_001D7F70.marked = func_120168(0, D_001ED970) != 0;
    D_001D8058.icon = func_11FFC0(2, 0xFF);
    FormatLevel(D_002FE3C8, 2);
    SetRow(2, D_002FE3C8);
    D_001D8058.marked = func_120168(1, D_001ED970) != 0;
    D_001D8140.icon = func_11FFC0(3, 0xFF);
    if (D_001ED970 == 3 || D_001ED970 == 0x16) {
        if (func_000520(6) != 0)
            FormatLevel(D_002FE3E8, 3);
        else
            func_09FAB0(D_002FE3E8, 0x440, func_123C28(0x9A), func_123C28(0xA0), 0);
    } else if (D_001ED970 == 6 || D_001ED970 == 0x17) {
        if (func_000520(0xF) != 0)
            FormatLevel(D_002FE3E8, 3);
        else
            func_09FAB0(D_002FE3E8, 0x440, func_123C28(0x99), func_123C28(0xA1), 0);
    }
    SetRow(3, D_002FE3E8);
    D_001D8140.marked = func_120168(2, D_001ED970) != 0;
    func_0A5478(0x137, &rect, 0.0f);
    InitFrame(&D_002FE330, &rect, 0x40602020);
    D_002FE330.border = 0;
    D_002FE330.flags |= 0x800;
}
