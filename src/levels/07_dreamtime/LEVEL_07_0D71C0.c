/* RAC5 role
 * Symbol: func_0D71C0
 * Name: FillSlotMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills a menu with four rows, one per item slot. Each row gets an
 *   icon in its record, a text with a name and a number, and two more values
 *   for the other columns. Row 0 shows a fixed text when func_132110 returns 0
 *   for index 0 in the current level. The last row shows a two part message
 *   instead of the number in levels 3 and 0x16, or 6 and 0x17, when
 *   func_000520 returns 0. Rows 1 to 3 are marked when func_132110 is not 0
 *   for index 0 to 2. At the end the frame of the menu is set up from a named
 *   rectangle with a translucent colour.
 * Evidence: The table D_00219140 has four rows (count at 0x4) and the four
 *   records at D_00218D88 are 0xE8 bytes apart. func_132008, func_131D08,
 *   func_131E10 and func_131F00 look up values by slot and kind. func_0B0708
 *   returns a named rectangle and func_0AD3E0 initializes the frame.
 *   D_0022F4F0 is the level number. What the four slots hold is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0D71C0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0D71C0 */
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

extern int D_0022F4F0;
extern const char D_00229400[];
extern const char D_00229408[];
extern const char D_00229410[];
extern MenuItem D_00218D88;
extern MenuItem D_00218E70;
extern MenuItem D_00218F58;
extern MenuItem D_00219040;
extern struct Table D_00219140;
extern Frame D_003427F0;
extern char D_00342848[];
extern char D_00342868[];
extern char D_00342888[];
extern char D_003428A8[];

extern int sprintf(char *text, const char *format, ...);
extern void func_0D71B8(void);
extern int func_000520(int index);
extern int func_132008(int slot, int kind);
extern int func_132110(int slot, int level);
extern int func_131E10(int slot, int kind, int index);
extern int func_131D08(int slot, int kind);
extern int func_131F00(int slot, int kind);
extern char *func_1354B0(int key);
extern int func_0BBA70(struct Table *table, unsigned int row, int value, unsigned int column);
extern int func_0AAD40(char *text, int id, char *first, char *second, char *third);
extern int func_0B0708(unsigned int id, Rect *out, float scale);
extern int func_0AA680(Rect *rect);
extern int func_0AA6B0(Rect *rect);
extern int func_0AA6E0(Rect *rect);
extern int func_0AA798(Rect *rect);
extern void func_0AD3E0(Frame *frame, short x, short y, short width, short height, int color);

static __inline__ void FormatLevel(char *text, int slot)
{
    sprintf(text, D_00229400, func_1354B0(0x1F4), func_131E10(slot, 0xFF, -1));
}

static __inline__ void SetRow(int row, char *text)
{
    func_0BBA70(&D_00219140, row, (int)text, 3);
    func_0BBA70(&D_00219140, row, func_131D08(row, 0xFF), 2);
    func_0BBA70(&D_00219140, row, func_131F00(row, 0xFF), 1);
}

static __inline__ void InitFrame(Frame *frame, Rect *rect, int color)
{
    func_0AD3E0(frame, func_0AA680(rect), func_0AA6B0(rect), func_0AA6E0(rect), func_0AA798(rect), color);
}

void func_0D71C0(void)
{
    Rect rect;

    func_0D71B8();
    D_00218D88.icon = func_132008(0, 0xFF);
    if (func_132110(0, D_0022F4F0) != 0)
        FormatLevel(D_00342848, 0);
    else
        sprintf(D_00342848, D_00229408, D_00229410);
    SetRow(0, D_00342848);
    D_00218E70.icon = func_132008(1, 0xFF);
    FormatLevel(D_00342868, 1);
    SetRow(1, D_00342868);
    D_00218E70.marked = func_132110(0, D_0022F4F0) != 0;
    D_00218F58.icon = func_132008(2, 0xFF);
    FormatLevel(D_00342888, 2);
    SetRow(2, D_00342888);
    D_00218F58.marked = func_132110(1, D_0022F4F0) != 0;
    D_00219040.icon = func_132008(3, 0xFF);
    if (D_0022F4F0 == 3 || D_0022F4F0 == 0x16) {
        if (func_000520(6) != 0)
            FormatLevel(D_003428A8, 3);
        else
            func_0AAD40(D_003428A8, 0x440, func_1354B0(0x9A), func_1354B0(0xA0), 0);
    } else if (D_0022F4F0 == 6 || D_0022F4F0 == 0x17) {
        if (func_000520(0xF) != 0)
            FormatLevel(D_003428A8, 3);
        else
            func_0AAD40(D_003428A8, 0x440, func_1354B0(0x99), func_1354B0(0xA1), 0);
    }
    SetRow(3, D_003428A8);
    D_00219040.marked = func_132110(2, D_0022F4F0) != 0;
    func_0B0708(0x137, &rect, 0.0f);
    InitFrame(&D_003427F0, &rect, 0x40602020);
    D_003427F0.border = 0;
    D_003427F0.flags |= 0x800;
}
