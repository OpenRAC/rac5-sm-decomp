/* RAC5 role
 * Symbol: func_0C4130
 * Name: FillSlotMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills a menu with four rows, one per item slot. Each row gets an
 *   icon in its record, a text with a name and a number, and two more values
 *   for the other columns. Row 0 shows a fixed text when func_10C5F0 returns 0
 *   for index 0 in the current level. The last row shows a two part message
 *   instead of the number in levels 3 and 0x16, or 6 and 0x17, when
 *   func_000340 returns 0. Rows 1 to 3 are marked when func_10C5F0 is not 0
 *   for index 0 to 2. At the end the frame of the menu is set up from a named
 *   rectangle with a translucent colour.
 * Evidence: The table D_001B3E70 has four rows (count at 0x4) and the four
 *   records at D_001B3AB8 are 0xE8 bytes apart. func_10C4E8, func_10C1E8,
 *   func_10C2F0 and func_10C3E0 look up values by slot and kind. func_09C688
 *   returns a named rectangle and func_099360 initializes the frame.
 *   D_001D16A0 is the level number. What the four slots hold is not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0C4130; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0C4130 */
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

extern int D_001D16A0;
extern const char D_001CA7C0[];
extern const char D_001CA7C8[];
extern const char D_001CA7D0[];
extern MenuItem D_001B3AB8;
extern MenuItem D_001B3BA0;
extern MenuItem D_001B3C88;
extern MenuItem D_001B3D70;
extern struct Table D_001B3E70;
extern Frame D_0027B0F0;
extern char D_0027B148[];
extern char D_0027B168[];
extern char D_0027B188[];
extern char D_0027B1A8[];

extern int sprintf(char *text, const char *format, ...);
extern void func_0C4128(void);
extern int func_000340(int index);
extern int func_10C4E8(int slot, int kind);
extern int func_10C5F0(int slot, int level);
extern int func_10C2F0(int slot, int kind, int index);
extern int func_10C1E8(int slot, int kind);
extern int func_10C3E0(int slot, int kind);
extern char *func_10F9D0(int key);
extern int func_0A8338(struct Table *table, unsigned int row, int value, unsigned int column);
extern int func_096C90(char *text, int id, char *first, char *second, char *third);
extern int func_09C688(unsigned int id, Rect *out, float scale);
extern int func_0965A0(Rect *rect);
extern int func_0965D0(Rect *rect);
extern int func_096600(Rect *rect);
extern int func_0966B8(Rect *rect);
extern void func_099360(Frame *frame, short x, short y, short width, short height, int color);

static __inline__ void FormatLevel(char *text, int slot)
{
    sprintf(text, D_001CA7C0, func_10F9D0(0x1F4), func_10C2F0(slot, 0xFF, -1));
}

static __inline__ void SetRow(int row, char *text)
{
    func_0A8338(&D_001B3E70, row, (int)text, 3);
    func_0A8338(&D_001B3E70, row, func_10C1E8(row, 0xFF), 2);
    func_0A8338(&D_001B3E70, row, func_10C3E0(row, 0xFF), 1);
}

static __inline__ void InitFrame(Frame *frame, Rect *rect, int color)
{
    func_099360(frame, func_0965A0(rect), func_0965D0(rect), func_096600(rect), func_0966B8(rect), color);
}

void func_0C4130(void)
{
    Rect rect;

    func_0C4128();
    D_001B3AB8.icon = func_10C4E8(0, 0xFF);
    if (func_10C5F0(0, D_001D16A0) != 0)
        FormatLevel(D_0027B148, 0);
    else
        sprintf(D_0027B148, D_001CA7C8, D_001CA7D0);
    SetRow(0, D_0027B148);
    D_001B3BA0.icon = func_10C4E8(1, 0xFF);
    FormatLevel(D_0027B168, 1);
    SetRow(1, D_0027B168);
    D_001B3BA0.marked = func_10C5F0(0, D_001D16A0) != 0;
    D_001B3C88.icon = func_10C4E8(2, 0xFF);
    FormatLevel(D_0027B188, 2);
    SetRow(2, D_0027B188);
    D_001B3C88.marked = func_10C5F0(1, D_001D16A0) != 0;
    D_001B3D70.icon = func_10C4E8(3, 0xFF);
    if (D_001D16A0 == 3 || D_001D16A0 == 0x16) {
        if (func_000340(6) != 0)
            FormatLevel(D_0027B1A8, 3);
        else
            func_096C90(D_0027B1A8, 0x440, func_10F9D0(0x9A), func_10F9D0(0xA0), 0);
    } else if (D_001D16A0 == 6 || D_001D16A0 == 0x17) {
        if (func_000340(0xF) != 0)
            FormatLevel(D_0027B1A8, 3);
        else
            func_096C90(D_0027B1A8, 0x440, func_10F9D0(0x99), func_10F9D0(0xA1), 0);
    }
    SetRow(3, D_0027B1A8);
    D_001B3D70.marked = func_10C5F0(2, D_001D16A0) != 0;
    func_09C688(0x137, &rect, 0.0f);
    InitFrame(&D_0027B0F0, &rect, 0x40602020);
    D_0027B0F0.border = 0;
    D_0027B0F0.flags |= 0x800;
}
