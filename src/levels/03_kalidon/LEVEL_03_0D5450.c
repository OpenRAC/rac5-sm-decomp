/* RAC5 role
 * Symbol: func_0D5450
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
 * Evidence: func_130878 returns the localized strings, func_0AE488 loads the
 *   layout box of each element and func_0AA510 prints centered text.
 *   D_0021D4C0 holds the list header with the row count and the selected row,
 *   D_0021D568 remembers the last selected entry. The name of the menu page
 *   and the meaning of the detail value are not proven.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0D5450; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0D5450 */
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

extern unsigned char *D_0020C62C;
extern MenuListHeader D_0021D4C0;
extern MenuEntry *D_0021D568;
extern MenuCache D_00347D70;
extern char D_002150B0[];
extern char D_0022D608[];
extern char D_0022D618[];

extern void func_0AC230(short x, short y, short right, short bottom, u32 color);
extern int func_0AE3D8(u32 id, int enable);
extern void func_0AE828(int id, u32 mask, float value);
extern int func_0AE488(u32 id, void *out, float zero);
extern int func_0A8400(u16 *position);
extern int func_0A8430(u16 *position);
extern char *func_130878(u32 id);
extern void func_0AA510(short x, short y, const char *text);
extern void func_0AA7C8(float xscale, float yscale, short x, short y, const char *text);
extern MenuEntry *func_0BA1F0(MenuListHeader *list);
extern MenuEntry *func_0BA220(MenuListHeader *list, u32 index);
extern void func_0BA248(MenuListHeader *list);
extern void func_0AB248(MenuCache *cache);
extern void func_0AB280(MenuCache *cache);
extern u32 func_0B28A0(char *resource);
extern void func_0A8A10(u32 texture);
extern void func_0A8A20(u32 color);
extern void func_0A9640(short x, short y, const char *text);
extern void func_0AF180(int id, int count, int x, int y, float xscale, float yscale,
                        u32 color, float u, float v);
extern u32 func_203908(float value);
extern int sprintf(char *dest, const char *format, ...);

void func_0D5450(void)
{
    u16 position[8];
    char buffer[256];
    float scale;
    MenuEntry *entry;
    u32 index;
    int top;
    int bottom;

    func_0AC230(0, 0, 0x1E0, 0x110, 0xFF000000u);
    func_0AE3D8(0x513, 0);
    func_0AE828(0x27, 0xFFFFFFFFu, 0.0f);
    func_0AE3D8(0x513, 1);

    func_0AE488(0x142, position, 0.0f);
    func_0AA510((short)func_0A8400(position), (short)position[6], func_130878(0x2AB));

    func_0AE488(0x138, position, 0.0f);
    func_0AA510((short)func_0A8400(position), (short)position[6], func_130878(0x1BD));

    func_0AE488(0x143, position, 0.0f);
    func_0AA510((short)func_0A8400(position), (short)position[6], func_130878(0x223));

    func_0AE488(0x135, position, 0.0f);
    scale = 1.0f;
    if (*(int *)(D_0020C62C + 0x3C) == 2)
        scale = 0.9f;
    func_0AA7C8(scale, scale, (short)func_0A8400(position), (short)position[6], func_130878(0x2AE));

    entry = func_0BA1F0(&D_0021D4C0);
    if (entry != 0) {
        D_00347D70.selected_name = func_130878(entry->name_id);
        if (D_0021D568 != entry) {
            func_0AB248(&D_00347D70);
            D_0021D568 = entry;
        }
        func_0AB280(&D_00347D70);
        func_0AE488(0x13D, position, 0.0f);
        sprintf(buffer, func_130878(0x2AF), entry->detail);
        func_0AA510((short)func_0A8400(position), (short)position[6], buffer);
    }

    func_0AE488(0x136, position, 0.0f);
    top = func_0A8400(position);
    func_0AE488(D_0021D4C0.selected + 0x13E, position, 0.0f);
    bottom = func_0A8430(position);
    func_0A8A10(func_0B28A0(D_002150B0));
    func_0AF180(0x513, 5, top, bottom + 3, 1.0f, 1.0f, 0xFFFFFFFFu, 0.0f, 0.0f);

    index = 0;
    if (D_0021D4C0.count != 0) {
        do {
            MenuEntry *row = func_0BA220(&D_0021D4C0, index);

            if (row != 0) {
                u32 elapsed;

                func_0AE488(index + 0x13E, position, 0.0f);
                elapsed = row->elapsed;
                func_0A8A20(0xFFFFFFFFu);
                if (elapsed == 0) {
                    sprintf(buffer, D_0022D608, func_130878(0x2B0));
                    func_0A9640((short)position[0], (short)position[6], buffer);
                } else {
                    u32 seconds = func_203908((float)elapsed * 0.033333335f);
                    sprintf(buffer, D_0022D618, seconds / 60, seconds % 60);
                    func_0AA510((short)func_0A8400(position), (short)position[6], buffer);
                }
            }
            index++;
        } while (index < D_0021D4C0.count);
    }
    func_0BA248(&D_0021D4C0);
}
