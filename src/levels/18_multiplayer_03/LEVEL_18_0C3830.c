/* RAC5 role
 * Symbol: func_0C3830
 * Name: FillSlotMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills a menu with four rows, one per item slot. Each row gets an
 *   icon in its record, a text with a name and a number, and two more values
 *   for the other columns. Row 0 shows a fixed text when func_10AC00 returns 0
 *   for index 0 in the current level. The last row shows a two part message
 *   instead of the number in levels 3 and 0x16, or 6 and 0x17, when
 *   func_000340 returns 0. Rows 1 to 3 are marked when func_10AC00 is not 0
 *   for index 0 to 2. At the end the frame of the menu is set up from a named
 *   rectangle with a translucent colour.
 * Evidence: The table D_001B4170 has four rows (count at 0x4) and the four
 *   records at D_001B3DB8 are 0xE8 bytes apart. func_10AAF8, func_10A7F8,
 *   func_10A900 and func_10A9F0 look up values by slot and kind. func_09BE08
 *   returns a named rectangle and func_098AE0 initializes the frame.
 *   D_001D1A20 is the level number. What the four slots hold is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0C3830; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0C3830 */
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

extern int D_001D1A20;
extern const char D_001CAB40[];
extern const char D_001CAB48[];
extern const char D_001CAB50[];
extern MenuItem D_001B3DB8;
extern MenuItem D_001B3EA0;
extern MenuItem D_001B3F88;
extern MenuItem D_001B4070;
extern struct Table D_001B4170;
extern Frame D_0027B2F0;
extern char D_0027B348[];
extern char D_0027B368[];
extern char D_0027B388[];
extern char D_0027B3A8[];

extern int sprintf(char *text, const char *format, ...);
extern void func_0C3828(void);
extern int func_000340(int index);
extern int func_10AAF8(int slot, int kind);
extern int func_10AC00(int slot, int level);
extern int func_10A900(int slot, int kind, int index);
extern int func_10A7F8(int slot, int kind);
extern int func_10A9F0(int slot, int kind);
extern char *func_10DFE0(int key);
extern int func_0A7A38(struct Table *table, unsigned int row, int value, unsigned int column);
extern int func_096410(char *text, int id, char *first, char *second, char *third);
extern int func_09BE08(unsigned int id, Rect *out, float scale);
extern int func_095D20(Rect *rect);
extern int func_095D50(Rect *rect);
extern int func_095D80(Rect *rect);
extern int func_095E38(Rect *rect);
extern void func_098AE0(Frame *frame, short x, short y, short width, short height, int color);

static __inline__ void FormatLevel(char *text, int slot)
{
    sprintf(text, D_001CAB40, func_10DFE0(0x1F4), func_10A900(slot, 0xFF, -1));
}

static __inline__ void SetRow(int row, char *text)
{
    func_0A7A38(&D_001B4170, row, (int)text, 3);
    func_0A7A38(&D_001B4170, row, func_10A7F8(row, 0xFF), 2);
    func_0A7A38(&D_001B4170, row, func_10A9F0(row, 0xFF), 1);
}

static __inline__ void InitFrame(Frame *frame, Rect *rect, int color)
{
    func_098AE0(frame, func_095D20(rect), func_095D50(rect), func_095D80(rect), func_095E38(rect), color);
}

void func_0C3830(void)
{
    Rect rect;

    func_0C3828();
    D_001B3DB8.icon = func_10AAF8(0, 0xFF);
    if (func_10AC00(0, D_001D1A20) != 0)
        FormatLevel(D_0027B348, 0);
    else
        sprintf(D_0027B348, D_001CAB48, D_001CAB50);
    SetRow(0, D_0027B348);
    D_001B3EA0.icon = func_10AAF8(1, 0xFF);
    FormatLevel(D_0027B368, 1);
    SetRow(1, D_0027B368);
    D_001B3EA0.marked = func_10AC00(0, D_001D1A20) != 0;
    D_001B3F88.icon = func_10AAF8(2, 0xFF);
    FormatLevel(D_0027B388, 2);
    SetRow(2, D_0027B388);
    D_001B3F88.marked = func_10AC00(1, D_001D1A20) != 0;
    D_001B4070.icon = func_10AAF8(3, 0xFF);
    if (D_001D1A20 == 3 || D_001D1A20 == 0x16) {
        if (func_000340(6) != 0)
            FormatLevel(D_0027B3A8, 3);
        else
            func_096410(D_0027B3A8, 0x440, func_10DFE0(0x9A), func_10DFE0(0xA0), 0);
    } else if (D_001D1A20 == 6 || D_001D1A20 == 0x17) {
        if (func_000340(0xF) != 0)
            FormatLevel(D_0027B3A8, 3);
        else
            func_096410(D_0027B3A8, 0x440, func_10DFE0(0x99), func_10DFE0(0xA1), 0);
    }
    SetRow(3, D_0027B3A8);
    D_001B4070.marked = func_10AC00(2, D_001D1A20) != 0;
    func_09BE08(0x137, &rect, 0.0f);
    InitFrame(&D_0027B2F0, &rect, 0x40602020);
    D_0027B2F0.border = 0;
    D_0027B2F0.flags |= 0x800;
}
