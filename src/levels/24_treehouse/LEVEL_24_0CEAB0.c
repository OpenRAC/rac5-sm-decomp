/* RAC5 role
 * Symbol: func_0CEAB0
 * Name: FillSlotMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills a menu with four rows, one per item slot. Each row gets an
 *   icon in its record, a text with a name and a number, and two more values
 *   for the other columns. Row 0 shows a fixed text when func_124C10 returns 0
 *   for index 0 in the current level. The last row shows a two part message
 *   instead of the number in levels 3 and 0x16, or 6 and 0x17, when
 *   func_0003B8 returns 0. Rows 1 to 3 are marked when func_124C10 is not 0
 *   for index 0 to 2. At the end the frame of the menu is set up from a named
 *   rectangle with a translucent colour.
 * Evidence: The table D_001D5AC0 has four rows (count at 0x4) and the four
 *   records at D_001D5708 are 0xE8 bytes apart. func_124B08, func_124808,
 *   func_124910 and func_124A00 look up values by slot and kind. func_0A7F80
 *   returns a named rectangle and func_0A4C58 initializes the frame.
 *   D_001EB570 is the level number. What the four slots hold is not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0CEAB0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0CEAB0 */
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

extern int D_001EB570;
extern const char D_001E5480[];
extern const char D_001E5488[];
extern const char D_001E5490[];
extern MenuItem D_001D5708;
extern MenuItem D_001D57F0;
extern MenuItem D_001D58D8;
extern MenuItem D_001D59C0;
extern struct Table D_001D5AC0;
extern Frame D_002F8DB0;
extern char D_002F8E08[];
extern char D_002F8E28[];
extern char D_002F8E48[];
extern char D_002F8E68[];

extern int sprintf(char *text, const char *format, ...);
extern void func_0CEAA8(void);
extern int func_0003B8(int index);
extern int func_124B08(int slot, int kind);
extern int func_124C10(int slot, int level);
extern int func_124910(int slot, int kind, int index);
extern int func_124808(int slot, int kind);
extern int func_124A00(int slot, int kind);
extern char *func_127FB0(int key);
extern int func_0B32A0(struct Table *table, unsigned int row, int value, unsigned int column);
extern int func_0A25B8(char *text, int id, char *first, char *second, char *third);
extern int func_0A7F80(unsigned int id, Rect *out, float scale);
extern int func_0A1EF8(Rect *rect);
extern int func_0A1F28(Rect *rect);
extern int func_0A1F58(Rect *rect);
extern int func_0A2010(Rect *rect);
extern void func_0A4C58(Frame *frame, short x, short y, short width, short height, int color);

static __inline__ void FormatLevel(char *text, int slot)
{
    sprintf(text, D_001E5480, func_127FB0(0x1F4), func_124910(slot, 0xFF, -1));
}

static __inline__ void SetRow(int row, char *text)
{
    func_0B32A0(&D_001D5AC0, row, (int)text, 3);
    func_0B32A0(&D_001D5AC0, row, func_124808(row, 0xFF), 2);
    func_0B32A0(&D_001D5AC0, row, func_124A00(row, 0xFF), 1);
}

static __inline__ void InitFrame(Frame *frame, Rect *rect, int color)
{
    func_0A4C58(frame, func_0A1EF8(rect), func_0A1F28(rect), func_0A1F58(rect), func_0A2010(rect), color);
}

void func_0CEAB0(void)
{
    Rect rect;

    func_0CEAA8();
    D_001D5708.icon = func_124B08(0, 0xFF);
    if (func_124C10(0, D_001EB570) != 0)
        FormatLevel(D_002F8E08, 0);
    else
        sprintf(D_002F8E08, D_001E5488, D_001E5490);
    SetRow(0, D_002F8E08);
    D_001D57F0.icon = func_124B08(1, 0xFF);
    FormatLevel(D_002F8E28, 1);
    SetRow(1, D_002F8E28);
    D_001D57F0.marked = func_124C10(0, D_001EB570) != 0;
    D_001D58D8.icon = func_124B08(2, 0xFF);
    FormatLevel(D_002F8E48, 2);
    SetRow(2, D_002F8E48);
    D_001D58D8.marked = func_124C10(1, D_001EB570) != 0;
    D_001D59C0.icon = func_124B08(3, 0xFF);
    if (D_001EB570 == 3 || D_001EB570 == 0x16) {
        if (func_0003B8(6) != 0)
            FormatLevel(D_002F8E68, 3);
        else
            func_0A25B8(D_002F8E68, 0x440, func_127FB0(0x9A), func_127FB0(0xA0), 0);
    } else if (D_001EB570 == 6 || D_001EB570 == 0x17) {
        if (func_0003B8(0xF) != 0)
            FormatLevel(D_002F8E68, 3);
        else
            func_0A25B8(D_002F8E68, 0x440, func_127FB0(0x99), func_127FB0(0xA1), 0);
    }
    SetRow(3, D_002F8E68);
    D_001D59C0.marked = func_124C10(2, D_001EB570) != 0;
    func_0A7F80(0x137, &rect, 0.0f);
    InitFrame(&D_002F8DB0, &rect, 0x40602020);
    D_002F8DB0.border = 0;
    D_002F8DB0.flags |= 0x800;
}
