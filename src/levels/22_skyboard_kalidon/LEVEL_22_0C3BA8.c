/* RAC5 role
 * Symbol: func_0C3BA8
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
 * Evidence: func_109980 returns the localized strings, func_09CD18 loads the
 *   layout box of each element and func_098DA0 prints centered text.
 *   D_001641C0 holds the list header with the row count and the selected row,
 *   D_00164268 remembers the last selected entry. The name of the menu page
 *   and the meaning of the detail value are not proven.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0C3BA8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0C3BA8 */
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

extern unsigned char *D_0015332C;
extern MenuListHeader D_001641C0;
extern MenuEntry *D_00164268;
extern MenuCache D_00282AB0;
extern char D_0015BDB0[];
extern char D_00171B88[];
extern char D_00171B98[];

extern void func_09AAC0(short x, short y, short right, short bottom, u32 color);
extern int func_09CC68(u32 id, int enable);
extern void func_09D0B8(int id, u32 mask, float value);
extern int func_09CD18(u32 id, void *out, float zero);
extern int func_096C90(u16 *position);
extern int func_096CC0(u16 *position);
extern char *func_109980(u32 id);
extern void func_098DA0(short x, short y, const char *text);
extern void func_099058(float xscale, float yscale, short x, short y, const char *text);
extern MenuEntry *func_0A88B0(MenuListHeader *list);
extern MenuEntry *func_0A88E0(MenuListHeader *list, u32 index);
extern void func_0A8908(MenuListHeader *list);
extern void func_099AD8(MenuCache *cache);
extern void func_099B10(MenuCache *cache);
extern u32 func_0A1138(char *resource);
extern void func_0972A0(u32 texture);
extern void func_0972B0(u32 color);
extern void func_097ED0(short x, short y, const char *text);
extern void func_09DA10(int id, int count, int x, int y, float xscale, float yscale,
                        u32 color, float u, float v);
extern u32 func_14A630(float value);
extern int sprintf(char *dest, const char *format, ...);

void func_0C3BA8(void)
{
    u16 position[8];
    char buffer[256];
    float scale;
    MenuEntry *entry;
    u32 index;
    int top;
    int bottom;

    func_09AAC0(0, 0, 0x1E0, 0x110, 0xFF000000u);
    func_09CC68(0x513, 0);
    func_09D0B8(0x27, 0xFFFFFFFFu, 0.0f);
    func_09CC68(0x513, 1);

    func_09CD18(0x142, position, 0.0f);
    func_098DA0((short)func_096C90(position), (short)position[6], func_109980(0x2AB));

    func_09CD18(0x138, position, 0.0f);
    func_098DA0((short)func_096C90(position), (short)position[6], func_109980(0x1BD));

    func_09CD18(0x143, position, 0.0f);
    func_098DA0((short)func_096C90(position), (short)position[6], func_109980(0x223));

    func_09CD18(0x135, position, 0.0f);
    scale = 1.0f;
    if (*(int *)(D_0015332C + 0x3C) == 2)
        scale = 0.9f;
    func_099058(scale, scale, (short)func_096C90(position), (short)position[6], func_109980(0x2AE));

    entry = func_0A88B0(&D_001641C0);
    if (entry != 0) {
        D_00282AB0.selected_name = func_109980(entry->name_id);
        if (D_00164268 != entry) {
            func_099AD8(&D_00282AB0);
            D_00164268 = entry;
        }
        func_099B10(&D_00282AB0);
        func_09CD18(0x13D, position, 0.0f);
        sprintf(buffer, func_109980(0x2AF), entry->detail);
        func_098DA0((short)func_096C90(position), (short)position[6], buffer);
    }

    func_09CD18(0x136, position, 0.0f);
    top = func_096C90(position);
    func_09CD18(D_001641C0.selected + 0x13E, position, 0.0f);
    bottom = func_096CC0(position);
    func_0972A0(func_0A1138(D_0015BDB0));
    func_09DA10(0x513, 5, top, bottom + 3, 1.0f, 1.0f, 0xFFFFFFFFu, 0.0f, 0.0f);

    index = 0;
    if (D_001641C0.count != 0) {
        do {
            MenuEntry *row = func_0A88E0(&D_001641C0, index);

            if (row != 0) {
                u32 elapsed;

                func_09CD18(index + 0x13E, position, 0.0f);
                elapsed = row->elapsed;
                func_0972B0(0xFFFFFFFFu);
                if (elapsed == 0) {
                    sprintf(buffer, D_00171B88, func_109980(0x2B0));
                    func_097ED0((short)position[0], (short)position[6], buffer);
                } else {
                    u32 seconds = func_14A630((float)elapsed * 0.033333335f);
                    sprintf(buffer, D_00171B98, seconds / 60, seconds % 60);
                    func_098DA0((short)func_096C90(position), (short)position[6], buffer);
                }
            }
            index++;
        } while (index < D_001641C0.count);
    }
    func_0A8908(&D_001641C0);
}
