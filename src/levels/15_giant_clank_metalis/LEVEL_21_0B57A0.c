/* RAC5 role
 * Symbol: func_0B57A0
 * Name: FillSlotMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills a menu with four rows, one per item slot. Each row gets an
 *   icon in its record, a text with a name and a number, and two more values
 *   for the other columns. Row 0 shows a fixed text when func_0F0500 returns 0
 *   for index 0 in the current level. The last row shows a two part message
 *   instead of the number in levels 3 and 0x16, or 6 and 0x17, when
 *   func_0003B8 returns 0. Rows 1 to 3 are marked when func_0F0500 is not 0
 *   for index 0 to 2. At the end the frame of the menu is set up from a named
 *   rectangle with a translucent colour.
 * Evidence: The table D_00159AC0 has four rows (count at 0x4) and the four
 *   records at D_00159708 are 0xE8 bytes apart. func_0F03F8, func_0F00F8,
 *   func_0F0200 and func_0F02F0 look up values by slot and kind. func_08EFD0
 *   returns a named rectangle and func_08BCA8 initializes the frame.
 *   D_0016EF70 is the level number. What the four slots hold is not known.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x0B57A0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x0B57A0 */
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

extern int D_0016EF70;
extern const char D_00168E80[];
extern const char D_00168E88[];
extern const char D_00168E90[];
extern MenuItem D_00159708;
extern MenuItem D_001597F0;
extern MenuItem D_001598D8;
extern MenuItem D_001599C0;
extern struct Table D_00159AC0;
extern Frame D_00244730;
extern char D_00244788[];
extern char D_002447A8[];
extern char D_002447C8[];
extern char D_002447E8[];

extern int sprintf(char *text, const char *format, ...);
extern void func_0B5798(void);
extern int func_0003B8(int index);
extern int func_0F03F8(int slot, int kind);
extern int func_0F0500(int slot, int level);
extern int func_0F0200(int slot, int kind, int index);
extern int func_0F00F8(int slot, int kind);
extern int func_0F02F0(int slot, int kind);
extern char *func_0F1378(int key);
extern int func_09A058(struct Table *table, unsigned int row, int value, unsigned int column);
extern int func_089608(char *text, int id, char *first, char *second, char *third);
extern int func_08EFD0(unsigned int id, Rect *out, float scale);
extern int func_088F48(Rect *rect);
extern int func_088F78(Rect *rect);
extern int func_088FA8(Rect *rect);
extern int func_089060(Rect *rect);
extern void func_08BCA8(Frame *frame, short x, short y, short width, short height, int color);

static __inline__ void FormatLevel(char *text, int slot)
{
    sprintf(text, D_00168E80, func_0F1378(0x1F4), func_0F0200(slot, 0xFF, -1));
}

static __inline__ void SetRow(int row, char *text)
{
    func_09A058(&D_00159AC0, row, (int)text, 3);
    func_09A058(&D_00159AC0, row, func_0F00F8(row, 0xFF), 2);
    func_09A058(&D_00159AC0, row, func_0F02F0(row, 0xFF), 1);
}

static __inline__ void InitFrame(Frame *frame, Rect *rect, int color)
{
    func_08BCA8(frame, func_088F48(rect), func_088F78(rect), func_088FA8(rect), func_089060(rect), color);
}

void func_0B57A0(void)
{
    Rect rect;

    func_0B5798();
    D_00159708.icon = func_0F03F8(0, 0xFF);
    if (func_0F0500(0, D_0016EF70) != 0)
        FormatLevel(D_00244788, 0);
    else
        sprintf(D_00244788, D_00168E88, D_00168E90);
    SetRow(0, D_00244788);
    D_001597F0.icon = func_0F03F8(1, 0xFF);
    FormatLevel(D_002447A8, 1);
    SetRow(1, D_002447A8);
    D_001597F0.marked = func_0F0500(0, D_0016EF70) != 0;
    D_001598D8.icon = func_0F03F8(2, 0xFF);
    FormatLevel(D_002447C8, 2);
    SetRow(2, D_002447C8);
    D_001598D8.marked = func_0F0500(1, D_0016EF70) != 0;
    D_001599C0.icon = func_0F03F8(3, 0xFF);
    if (D_0016EF70 == 3 || D_0016EF70 == 0x16) {
        if (func_0003B8(6) != 0)
            FormatLevel(D_002447E8, 3);
        else
            func_089608(D_002447E8, 0x440, func_0F1378(0x9A), func_0F1378(0xA0), 0);
    } else if (D_0016EF70 == 6 || D_0016EF70 == 0x17) {
        if (func_0003B8(0xF) != 0)
            FormatLevel(D_002447E8, 3);
        else
            func_089608(D_002447E8, 0x440, func_0F1378(0x99), func_0F1378(0xA1), 0);
    }
    SetRow(3, D_002447E8);
    D_001599C0.marked = func_0F0500(2, D_0016EF70) != 0;
    func_08EFD0(0x137, &rect, 0.0f);
    InitFrame(&D_00244730, &rect, 0x40602020);
    D_00244730.border = 0;
    D_00244730.flags |= 0x800;
}
