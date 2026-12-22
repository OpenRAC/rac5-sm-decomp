/* RAC5 role
 * Symbol: func_0D5160
 * Name: FillSlotMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills a menu with four rows, one per item slot. Each row gets an
 *   icon in its record, a text with a name and a number, and two more values
 *   for the other columns. Row 0 shows a fixed text when func_12F110 returns 0
 *   for index 0 in the current level. The last row shows a two part message
 *   instead of the number in levels 3 and 0x16, or 6 and 0x17, when
 *   func_000520 returns 0. Rows 1 to 3 are marked when func_12F110 is not 0
 *   for index 0 to 2. At the end the frame of the menu is set up from a named
 *   rectangle with a translucent colour.
 * Evidence: The table D_00204E40 has four rows (count at 0x4) and the four
 *   records at D_00204A88 are 0xE8 bytes apart. func_12F008, func_12ED08,
 *   func_12EE10 and func_12EF00 look up values by slot and kind. func_0AE708
 *   returns a named rectangle and func_0AB3E0 initializes the frame.
 *   D_0021A7F0 is the level number. What the four slots hold is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0D5160; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0D5160 */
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

extern int D_0021A7F0;
extern const char D_00214700[];
extern const char D_00214708[];
extern const char D_00214710[];
extern MenuItem D_00204A88;
extern MenuItem D_00204B70;
extern MenuItem D_00204C58;
extern MenuItem D_00204D40;
extern struct Table D_00204E40;
extern Frame D_0032CEF0;
extern char D_0032CF48[];
extern char D_0032CF68[];
extern char D_0032CF88[];
extern char D_0032CFA8[];

extern int sprintf(char *text, const char *format, ...);
extern void func_0D5158(void);
extern int func_000520(int index);
extern int func_12F008(int slot, int kind);
extern int func_12F110(int slot, int level);
extern int func_12EE10(int slot, int kind, int index);
extern int func_12ED08(int slot, int kind);
extern int func_12EF00(int slot, int kind);
extern char *func_1324B0(int key);
extern int func_0B9A10(struct Table *table, unsigned int row, int value, unsigned int column);
extern int func_0A8D40(char *text, int id, char *first, char *second, char *third);
extern int func_0AE708(unsigned int id, Rect *out, float scale);
extern int func_0A8680(Rect *rect);
extern int func_0A86B0(Rect *rect);
extern int func_0A86E0(Rect *rect);
extern int func_0A8798(Rect *rect);
extern void func_0AB3E0(Frame *frame, short x, short y, short width, short height, int color);

static __inline__ void FormatLevel(char *text, int slot)
{
    sprintf(text, D_00214700, func_1324B0(0x1F4), func_12EE10(slot, 0xFF, -1));
}

static __inline__ void SetRow(int row, char *text)
{
    func_0B9A10(&D_00204E40, row, (int)text, 3);
    func_0B9A10(&D_00204E40, row, func_12ED08(row, 0xFF), 2);
    func_0B9A10(&D_00204E40, row, func_12EF00(row, 0xFF), 1);
}

static __inline__ void InitFrame(Frame *frame, Rect *rect, int color)
{
    func_0AB3E0(frame, func_0A8680(rect), func_0A86B0(rect), func_0A86E0(rect), func_0A8798(rect), color);
}

void func_0D5160(void)
{
    Rect rect;

    func_0D5158();
    D_00204A88.icon = func_12F008(0, 0xFF);
    if (func_12F110(0, D_0021A7F0) != 0)
        FormatLevel(D_0032CF48, 0);
    else
        sprintf(D_0032CF48, D_00214708, D_00214710);
    SetRow(0, D_0032CF48);
    D_00204B70.icon = func_12F008(1, 0xFF);
    FormatLevel(D_0032CF68, 1);
    SetRow(1, D_0032CF68);
    D_00204B70.marked = func_12F110(0, D_0021A7F0) != 0;
    D_00204C58.icon = func_12F008(2, 0xFF);
    FormatLevel(D_0032CF88, 2);
    SetRow(2, D_0032CF88);
    D_00204C58.marked = func_12F110(1, D_0021A7F0) != 0;
    D_00204D40.icon = func_12F008(3, 0xFF);
    if (D_0021A7F0 == 3 || D_0021A7F0 == 0x16) {
        if (func_000520(6) != 0)
            FormatLevel(D_0032CFA8, 3);
        else
            func_0A8D40(D_0032CFA8, 0x440, func_1324B0(0x9A), func_1324B0(0xA0), 0);
    } else if (D_0021A7F0 == 6 || D_0021A7F0 == 0x17) {
        if (func_000520(0xF) != 0)
            FormatLevel(D_0032CFA8, 3);
        else
            func_0A8D40(D_0032CFA8, 0x440, func_1324B0(0x99), func_1324B0(0xA1), 0);
    }
    SetRow(3, D_0032CFA8);
    D_00204D40.marked = func_12F110(2, D_0021A7F0) != 0;
    func_0AE708(0x137, &rect, 0.0f);
    InitFrame(&D_0032CEF0, &rect, 0x40602020);
    D_0032CEF0.border = 0;
    D_0032CEF0.flags |= 0x800;
}
