/* RAC5 role
 * Symbol: func_0C4858
 * Name: FillSlotMenu
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Fills a menu with four rows, one per item slot. Each row gets an
 *   icon in its record, a text with a name and a number, and two more values
 *   for the other columns. Row 0 shows a fixed text when func_10BF50 returns 0
 *   for index 0 in the current level. The last row shows a two part message
 *   instead of the number in levels 3 and 0x16, or 6 and 0x17, when
 *   func_000340 returns 0. Rows 1 to 3 are marked when func_10BF50 is not 0
 *   for index 0 to 2. At the end the frame of the menu is set up from a named
 *   rectangle with a translucent colour.
 * Evidence: The table D_001B2CF0 has four rows (count at 0x4) and the four
 *   records at D_001B2938 are 0xE8 bytes apart. func_10BE48, func_10BB48,
 *   func_10BC50 and func_10BD40 look up values by slot and kind. func_09CDF8
 *   returns a named rectangle and func_099AD0 initializes the frame.
 *   D_001D04A0 is the level number. What the four slots hold is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0C4858; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0C4858 */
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

extern int D_001D04A0;
extern const char D_001C95C0[];
extern const char D_001C95C8[];
extern const char D_001C95D0[];
extern MenuItem D_001B2938;
extern MenuItem D_001B2A20;
extern MenuItem D_001B2B08;
extern MenuItem D_001B2BF0;
extern struct Table D_001B2CF0;
extern Frame D_0027AF70;
extern char D_0027AFC8[];
extern char D_0027AFE8[];
extern char D_0027B008[];
extern char D_0027B028[];

extern int sprintf(char *text, const char *format, ...);
extern void func_0C4850(void);
extern int func_000340(int index);
extern int func_10BE48(int slot, int kind);
extern int func_10BF50(int slot, int level);
extern int func_10BC50(int slot, int kind, int index);
extern int func_10BB48(int slot, int kind);
extern int func_10BD40(int slot, int kind);
extern char *func_10F330(int key);
extern int func_0A8A60(struct Table *table, unsigned int row, int value, unsigned int column);
extern int func_097400(char *text, int id, char *first, char *second, char *third);
extern int func_09CDF8(unsigned int id, Rect *out, float scale);
extern int func_096D10(Rect *rect);
extern int func_096D40(Rect *rect);
extern int func_096D70(Rect *rect);
extern int func_096E28(Rect *rect);
extern void func_099AD0(Frame *frame, short x, short y, short width, short height, int color);

static __inline__ void FormatLevel(char *text, int slot)
{
    sprintf(text, D_001C95C0, func_10F330(0x1F4), func_10BC50(slot, 0xFF, -1));
}

static __inline__ void SetRow(int row, char *text)
{
    func_0A8A60(&D_001B2CF0, row, (int)text, 3);
    func_0A8A60(&D_001B2CF0, row, func_10BB48(row, 0xFF), 2);
    func_0A8A60(&D_001B2CF0, row, func_10BD40(row, 0xFF), 1);
}

static __inline__ void InitFrame(Frame *frame, Rect *rect, int color)
{
    func_099AD0(frame, func_096D10(rect), func_096D40(rect), func_096D70(rect), func_096E28(rect), color);
}

void func_0C4858(void)
{
    Rect rect;

    func_0C4850();
    D_001B2938.icon = func_10BE48(0, 0xFF);
    if (func_10BF50(0, D_001D04A0) != 0)
        FormatLevel(D_0027AFC8, 0);
    else
        sprintf(D_0027AFC8, D_001C95C8, D_001C95D0);
    SetRow(0, D_0027AFC8);
    D_001B2A20.icon = func_10BE48(1, 0xFF);
    FormatLevel(D_0027AFE8, 1);
    SetRow(1, D_0027AFE8);
    D_001B2A20.marked = func_10BF50(0, D_001D04A0) != 0;
    D_001B2B08.icon = func_10BE48(2, 0xFF);
    FormatLevel(D_0027B008, 2);
    SetRow(2, D_0027B008);
    D_001B2B08.marked = func_10BF50(1, D_001D04A0) != 0;
    D_001B2BF0.icon = func_10BE48(3, 0xFF);
    if (D_001D04A0 == 3 || D_001D04A0 == 0x16) {
        if (func_000340(6) != 0)
            FormatLevel(D_0027B028, 3);
        else
            func_097400(D_0027B028, 0x440, func_10F330(0x9A), func_10F330(0xA0), 0);
    } else if (D_001D04A0 == 6 || D_001D04A0 == 0x17) {
        if (func_000340(0xF) != 0)
            FormatLevel(D_0027B028, 3);
        else
            func_097400(D_0027B028, 0x440, func_10F330(0x99), func_10F330(0xA1), 0);
    }
    SetRow(3, D_0027B028);
    D_001B2BF0.marked = func_10BF50(2, D_001D04A0) != 0;
    func_09CDF8(0x137, &rect, 0.0f);
    InitFrame(&D_0027AF70, &rect, 0x40602020);
    D_0027AF70.border = 0;
    D_0027AF70.flags |= 0x800;
}
