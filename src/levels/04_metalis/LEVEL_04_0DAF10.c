/* RAC5 role
 * Symbol: func_0DAF10
 * Name: DrawMissionMenu
 * Kind: inferred
 * Subsystem: HUD / Menu
 * Confidence: medium
 * Behavior: Draws a full-screen menu page: a black background, four
 *   localized captions, the name and detail text of the selected list entry, a
 *   highlight pane at the selected row, and one status text per list row. A
 *   row shows a fixed localized text when its elapsed count is zero and a
 *   minutes and seconds text otherwise. The scrolling name text is reset when
 *   the selected entry changes.
 * Evidence: func_13E930 returns the localized strings, func_0B3958 loads the
 *   layout box of each element and func_0AF9E0 prints centered text.
 *   D_0021E300 holds the list header with the row count and the selected row,
 *   D_0021E3A8 remembers the last selected entry. The name of the menu page
 *   and the meaning of the detail value are not proven.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0DAF10; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0DAF10 */
/* LEVEL_01.REL:0x0D5668 -- draw a menu and its timed entries. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad[0xD0];
    u32 name_id;
    u32 elapsed;
    u32 detail;
} MenuEntry;

typedef struct {
    char pad[0x14];
    char *selected_name;
} MenuCache;

typedef struct {
    u32 reserved;
    u32 count;
    u32 selected;
} MenuListHeader;

extern unsigned char *D_0020D12C;
extern MenuListHeader D_0021E300;
extern MenuEntry *D_0021E3A8;
extern MenuCache D_003476F0;
extern char D_00215EF0[];
extern char D_0022E088[];
extern char D_0022E098[];

extern void func_0B1700(short x, short y, short right, short bottom, u32 color);
extern int func_0B38A8(u32 id, int enable);
extern void func_0B3CF8(int id, u32 mask, float value);
extern int func_0B3958(u32 id, void *out, float zero);
extern int func_0AD890(u16 *position);
extern int func_0AD8C0(u16 *position);
extern char *func_13E930(u32 id);
extern void func_0AF9E0(short x, short y, const char *text);
extern void func_0AFC98(float xscale, float yscale, short x, short y, const char *text);
extern MenuEntry *func_0BFBE8(MenuListHeader *list);
extern MenuEntry *func_0BFC18(MenuListHeader *list, u32 index);
extern void func_0BFC40(MenuListHeader *list);
extern void func_0B0718(MenuCache *cache);
extern void func_0B0750(MenuCache *cache);
extern u32 func_0B8068(char *resource);
extern void func_0ADEE0(u32 texture);
extern void func_0ADEF0(u32 color);
extern void func_0AEB10(short x, short y, const char *text);
extern void func_0B4650(int id, int count, int x, int y, float xscale, float yscale,
                        u32 color, float u, float v);
extern u32 func_204438(float value);
extern int sprintf(char *dest, const char *format, ...);

void func_0DAF10(void)
{
    u16 position[8];
    char buffer[256];
    float scale;
    MenuEntry *entry;
    u32 index;
    int top;
    int bottom;

    func_0B1700(0, 0, 0x1E0, 0x110, 0xFF000000u);
    func_0B38A8(0x513, 0);
    func_0B3CF8(0x27, 0xFFFFFFFFu, 0.0f);
    func_0B38A8(0x513, 1);

    func_0B3958(0x142, position, 0.0f);
    func_0AF9E0((short)func_0AD890(position), (short)position[6], func_13E930(0x2AB));

    func_0B3958(0x138, position, 0.0f);
    func_0AF9E0((short)func_0AD890(position), (short)position[6], func_13E930(0x1BD));

    func_0B3958(0x143, position, 0.0f);
    func_0AF9E0((short)func_0AD890(position), (short)position[6], func_13E930(0x223));

    func_0B3958(0x135, position, 0.0f);
    scale = 1.0f;
    if (*(int *)(D_0020D12C + 0x3C) == 2)
        scale = 0.9f;
    func_0AFC98(scale, scale, (short)func_0AD890(position), (short)position[6], func_13E930(0x2AE));

    entry = func_0BFBE8(&D_0021E300);
    if (entry != 0) {
        D_003476F0.selected_name = func_13E930(entry->name_id);
        if (D_0021E3A8 != entry) {
            func_0B0718(&D_003476F0);
            D_0021E3A8 = entry;
        }
        func_0B0750(&D_003476F0);
        func_0B3958(0x13D, position, 0.0f);
        sprintf(buffer, func_13E930(0x2AF), entry->detail);
        func_0AF9E0((short)func_0AD890(position), (short)position[6], buffer);
    }

    func_0B3958(0x136, position, 0.0f);
    top = func_0AD890(position);
    func_0B3958(D_0021E300.selected + 0x13E, position, 0.0f);
    bottom = func_0AD8C0(position);
    func_0ADEE0(func_0B8068(D_00215EF0));
    func_0B4650(0x513, 5, top, bottom + 3, 1.0f, 1.0f, 0xFFFFFFFFu, 0.0f, 0.0f);

    index = 0;
    if (D_0021E300.count != 0) {
        do {
            MenuEntry *row = func_0BFC18(&D_0021E300, index);

            if (row != 0) {
                u32 elapsed;

                func_0B3958(index + 0x13E, position, 0.0f);
                elapsed = row->elapsed;
                func_0ADEF0(0xFFFFFFFFu);
                if (elapsed == 0) {
                    sprintf(buffer, D_0022E088, func_13E930(0x2B0));
                    func_0AEB10((short)position[0], (short)position[6], buffer);
                } else {
                    u32 seconds = func_204438((float)elapsed * 0.033333335f);
                    sprintf(buffer, D_0022E098, seconds / 60, seconds % 60);
                    func_0AF9E0((short)func_0AD890(position), (short)position[6], buffer);
                }
            }
            index++;
        } while (index < D_0021E300.count);
    }
    func_0BFC40(&D_0021E300);
}
