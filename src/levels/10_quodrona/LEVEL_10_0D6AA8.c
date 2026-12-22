/* RAC5 role
 * Symbol: func_0D6AA8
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
 * Evidence: func_130310 returns the localized strings, func_0AF820 loads the
 *   layout box of each element and func_0AB8A8 prints centered text.
 *   D_0020DE40 holds the list header with the row count and the selected row,
 *   D_0020DEE8 remembers the last selected entry. The name of the menu page
 *   and the meaning of the detail value are not proven.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0D6AA8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0D6AA8 */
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

extern unsigned char *D_001FCFAC;
extern MenuListHeader D_0020DE40;
extern MenuEntry *D_0020DEE8;
extern MenuCache D_003362F0;
extern char D_00205A30[];
extern char D_0021D688[];
extern char D_0021D698[];

extern void func_0AD5C8(short x, short y, short right, short bottom, u32 color);
extern int func_0AF770(u32 id, int enable);
extern void func_0AFBC0(int id, u32 mask, float value);
extern int func_0AF820(u32 id, void *out, float zero);
extern int func_0A9798(u16 *position);
extern int func_0A97C8(u16 *position);
extern char *func_130310(u32 id);
extern void func_0AB8A8(short x, short y, const char *text);
extern void func_0ABB60(float xscale, float yscale, short x, short y, const char *text);
extern MenuEntry *func_0BB750(MenuListHeader *list);
extern MenuEntry *func_0BB780(MenuListHeader *list, u32 index);
extern void func_0BB7A8(MenuListHeader *list);
extern void func_0AC5E0(MenuCache *cache);
extern void func_0AC618(MenuCache *cache);
extern u32 func_0B3C90(char *resource);
extern void func_0A9DA8(u32 texture);
extern void func_0A9DB8(u32 color);
extern void func_0AA9D8(short x, short y, const char *text);
extern void func_0B0518(int id, int count, int x, int y, float xscale, float yscale,
                        u32 color, float u, float v);
extern u32 func_1F42D0(float value);
extern int sprintf(char *dest, const char *format, ...);

void func_0D6AA8(void)
{
    u16 position[8];
    char buffer[256];
    float scale;
    MenuEntry *entry;
    u32 index;
    int top;
    int bottom;

    func_0AD5C8(0, 0, 0x1E0, 0x110, 0xFF000000u);
    func_0AF770(0x513, 0);
    func_0AFBC0(0x27, 0xFFFFFFFFu, 0.0f);
    func_0AF770(0x513, 1);

    func_0AF820(0x142, position, 0.0f);
    func_0AB8A8((short)func_0A9798(position), (short)position[6], func_130310(0x2AB));

    func_0AF820(0x138, position, 0.0f);
    func_0AB8A8((short)func_0A9798(position), (short)position[6], func_130310(0x1BD));

    func_0AF820(0x143, position, 0.0f);
    func_0AB8A8((short)func_0A9798(position), (short)position[6], func_130310(0x223));

    func_0AF820(0x135, position, 0.0f);
    scale = 1.0f;
    if (*(int *)(D_001FCFAC + 0x3C) == 2)
        scale = 0.9f;
    func_0ABB60(scale, scale, (short)func_0A9798(position), (short)position[6], func_130310(0x2AE));

    entry = func_0BB750(&D_0020DE40);
    if (entry != 0) {
        D_003362F0.selected_name = func_130310(entry->name_id);
        if (D_0020DEE8 != entry) {
            func_0AC5E0(&D_003362F0);
            D_0020DEE8 = entry;
        }
        func_0AC618(&D_003362F0);
        func_0AF820(0x13D, position, 0.0f);
        sprintf(buffer, func_130310(0x2AF), entry->detail);
        func_0AB8A8((short)func_0A9798(position), (short)position[6], buffer);
    }

    func_0AF820(0x136, position, 0.0f);
    top = func_0A9798(position);
    func_0AF820(D_0020DE40.selected + 0x13E, position, 0.0f);
    bottom = func_0A97C8(position);
    func_0A9DA8(func_0B3C90(D_00205A30));
    func_0B0518(0x513, 5, top, bottom + 3, 1.0f, 1.0f, 0xFFFFFFFFu, 0.0f, 0.0f);

    index = 0;
    if (D_0020DE40.count != 0) {
        do {
            MenuEntry *row = func_0BB780(&D_0020DE40, index);

            if (row != 0) {
                u32 elapsed;

                func_0AF820(index + 0x13E, position, 0.0f);
                elapsed = row->elapsed;
                func_0A9DB8(0xFFFFFFFFu);
                if (elapsed == 0) {
                    sprintf(buffer, D_0021D688, func_130310(0x2B0));
                    func_0AA9D8((short)position[0], (short)position[6], buffer);
                } else {
                    u32 seconds = func_1F42D0((float)elapsed * 0.033333335f);
                    sprintf(buffer, D_0021D698, seconds / 60, seconds % 60);
                    func_0AB8A8((short)func_0A9798(position), (short)position[6], buffer);
                }
            }
            index++;
        } while (index < D_0020DE40.count);
    }
    func_0BB7A8(&D_0020DE40);
}
