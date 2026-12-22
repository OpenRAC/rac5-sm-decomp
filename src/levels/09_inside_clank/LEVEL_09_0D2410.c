/* RAC5 role
 * Symbol: func_0D2410
 * Name: FillSlotMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills a menu with four rows, one per item slot. Each row gets an
 *   icon in its record, a text with a name and a number, and two more values
 *   for the other columns. Row 0 shows a fixed text when func_1280A8 returns 0
 *   for index 0 in the current level. The last row shows a two part message
 *   instead of the number in levels 3 and 0x16, or 6 and 0x17, when
 *   func_000520 returns 0. Rows 1 to 3 are marked when func_1280A8 is not 0
 *   for index 0 to 2. At the end the frame of the menu is set up from a named
 *   rectangle with a translucent colour.
 * Evidence: The table D_001EEC40 has four rows (count at 0x4) and the four
 *   records at D_001EE888 are 0xE8 bytes apart. func_127FA0, func_127CA0,
 *   func_127DA8 and func_127E98 look up values by slot and kind. func_0AB9B8
 *   returns a named rectangle and func_0A8690 initializes the frame.
 *   D_002043F0 is the level number. What the four slots hold is not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0D2410; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0D2410 */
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

extern int D_002043F0;
extern const char D_001FE300[];
extern const char D_001FE308[];
extern const char D_001FE310[];
extern MenuItem D_001EE888;
extern MenuItem D_001EE970;
extern MenuItem D_001EEA58;
extern MenuItem D_001EEB40;
extern struct Table D_001EEC40;
extern Frame D_00314670;
extern char D_003146C8[];
extern char D_003146E8[];
extern char D_00314708[];
extern char D_00314728[];

extern int sprintf(char *text, const char *format, ...);
extern void func_0D2408(void);
extern int func_000520(int index);
extern int func_127FA0(int slot, int kind);
extern int func_1280A8(int slot, int level);
extern int func_127DA8(int slot, int kind, int index);
extern int func_127CA0(int slot, int kind);
extern int func_127E98(int slot, int kind);
extern char *func_12B448(int key);
extern int func_0B6CC0(struct Table *table, unsigned int row, int value, unsigned int column);
extern int func_0A5FF0(char *text, int id, char *first, char *second, char *third);
extern int func_0AB9B8(unsigned int id, Rect *out, float scale);
extern int func_0A5930(Rect *rect);
extern int func_0A5960(Rect *rect);
extern int func_0A5990(Rect *rect);
extern int func_0A5A48(Rect *rect);
extern void func_0A8690(Frame *frame, short x, short y, short width, short height, int color);

static __inline__ void FormatLevel(char *text, int slot)
{
    sprintf(text, D_001FE300, func_12B448(0x1F4), func_127DA8(slot, 0xFF, -1));
}

static __inline__ void SetRow(int row, char *text)
{
    func_0B6CC0(&D_001EEC40, row, (int)text, 3);
    func_0B6CC0(&D_001EEC40, row, func_127CA0(row, 0xFF), 2);
    func_0B6CC0(&D_001EEC40, row, func_127E98(row, 0xFF), 1);
}

static __inline__ void InitFrame(Frame *frame, Rect *rect, int color)
{
    func_0A8690(frame, func_0A5930(rect), func_0A5960(rect), func_0A5990(rect), func_0A5A48(rect), color);
}

void func_0D2410(void)
{
    Rect rect;

    func_0D2408();
    D_001EE888.icon = func_127FA0(0, 0xFF);
    if (func_1280A8(0, D_002043F0) != 0)
        FormatLevel(D_003146C8, 0);
    else
        sprintf(D_003146C8, D_001FE308, D_001FE310);
    SetRow(0, D_003146C8);
    D_001EE970.icon = func_127FA0(1, 0xFF);
    FormatLevel(D_003146E8, 1);
    SetRow(1, D_003146E8);
    D_001EE970.marked = func_1280A8(0, D_002043F0) != 0;
    D_001EEA58.icon = func_127FA0(2, 0xFF);
    FormatLevel(D_00314708, 2);
    SetRow(2, D_00314708);
    D_001EEA58.marked = func_1280A8(1, D_002043F0) != 0;
    D_001EEB40.icon = func_127FA0(3, 0xFF);
    if (D_002043F0 == 3 || D_002043F0 == 0x16) {
        if (func_000520(6) != 0)
            FormatLevel(D_00314728, 3);
        else
            func_0A5FF0(D_00314728, 0x440, func_12B448(0x9A), func_12B448(0xA0), 0);
    } else if (D_002043F0 == 6 || D_002043F0 == 0x17) {
        if (func_000520(0xF) != 0)
            FormatLevel(D_00314728, 3);
        else
            func_0A5FF0(D_00314728, 0x440, func_12B448(0x99), func_12B448(0xA1), 0);
    }
    SetRow(3, D_00314728);
    D_001EEB40.marked = func_1280A8(2, D_002043F0) != 0;
    func_0AB9B8(0x137, &rect, 0.0f);
    InitFrame(&D_00314670, &rect, 0x40602020);
    D_00314670.border = 0;
    D_00314670.flags |= 0x800;
}
