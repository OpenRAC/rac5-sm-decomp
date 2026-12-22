/* RAC5 role
 * Symbol: func_0AF290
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
 * Evidence: func_0E2118 returns the localized strings, func_0874F0 loads the
 *   layout box of each element and func_083578 prints centered text.
 *   D_001153D0 holds the list header with the row count and the selected row,
 *   D_00115478 remembers the last selected entry. The name of the menu page
 *   and the meaning of the detail value are not proven.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0AF290; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0AF290 */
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

extern unsigned char *D_00104194;
extern MenuListHeader D_001153D0;
extern MenuEntry *D_00115478;
extern MenuCache D_0019E7B0;
extern char D_0010D190[];
extern char D_0012A648[];
extern char D_0012A658[];

extern void func_085298(short x, short y, short right, short bottom, u32 color);
extern int func_087440(u32 id, int enable);
extern void func_087890(int id, u32 mask, float value);
extern int func_0874F0(u32 id, void *out, float zero);
extern int func_081408(u16 *position);
extern int func_081438(u16 *position);
extern char *func_0E2118(u32 id);
extern void func_083578(short x, short y, const char *text);
extern void func_083830(float xscale, float yscale, short x, short y, const char *text);
extern MenuEntry *func_093988(MenuListHeader *list);
extern MenuEntry *func_0939B8(MenuListHeader *list, u32 index);
extern void func_0939E0(MenuListHeader *list);
extern void func_0842B0(MenuCache *cache);
extern void func_0842E8(MenuCache *cache);
extern u32 func_08BB18(char *resource);
extern void func_081A48(u32 texture);
extern void func_081A58(u32 color);
extern void func_0826A8(short x, short y, const char *text);
extern void func_0881E8(int id, int count, int x, int y, float xscale, float yscale,
                        u32 color, float u, float v);
extern u32 func_0F9448(float value);
extern int sprintf(char *dest, const char *format, ...);

void func_0AF290(void)
{
    u16 position[8];
    char buffer[256];
    float scale;
    MenuEntry *entry;
    u32 index;
    int top;
    int bottom;

    func_085298(0, 0, 0x1E0, 0x110, 0xFF000000u);
    func_087440(0x513, 0);
    func_087890(0x27, 0xFFFFFFFFu, 0.0f);
    func_087440(0x513, 1);

    func_0874F0(0x142, position, 0.0f);
    func_083578((short)func_081408(position), (short)position[6], func_0E2118(0x2AB));

    func_0874F0(0x138, position, 0.0f);
    func_083578((short)func_081408(position), (short)position[6], func_0E2118(0x1BD));

    func_0874F0(0x143, position, 0.0f);
    func_083578((short)func_081408(position), (short)position[6], func_0E2118(0x223));

    func_0874F0(0x135, position, 0.0f);
    scale = 1.0f;
    if (*(int *)(D_00104194 + 0x3C) == 2)
        scale = 0.9f;
    func_083830(scale, scale, (short)func_081408(position), (short)position[6], func_0E2118(0x2AE));

    entry = func_093988(&D_001153D0);
    if (entry != 0) {
        D_0019E7B0.selected_name = func_0E2118(entry->name_id);
        if (D_00115478 != entry) {
            func_0842B0(&D_0019E7B0);
            D_00115478 = entry;
        }
        func_0842E8(&D_0019E7B0);
        func_0874F0(0x13D, position, 0.0f);
        sprintf(buffer, func_0E2118(0x2AF), entry->detail);
        func_083578((short)func_081408(position), (short)position[6], buffer);
    }

    func_0874F0(0x136, position, 0.0f);
    top = func_081408(position);
    func_0874F0(D_001153D0.selected + 0x13E, position, 0.0f);
    bottom = func_081438(position);
    func_081A48(func_08BB18(D_0010D190));
    func_0881E8(0x513, 5, top, bottom + 3, 1.0f, 1.0f, 0xFFFFFFFFu, 0.0f, 0.0f);

    index = 0;
    if (D_001153D0.count != 0) {
        do {
            MenuEntry *row = func_0939B8(&D_001153D0, index);

            if (row != 0) {
                u32 elapsed;

                func_0874F0(index + 0x13E, position, 0.0f);
                elapsed = row->elapsed;
                func_081A58(0xFFFFFFFFu);
                if (elapsed == 0) {
                    sprintf(buffer, D_0012A648, func_0E2118(0x2B0));
                    func_0826A8((short)position[0], (short)position[6], buffer);
                } else {
                    u32 seconds = func_0F9448((float)elapsed * 0.033333335f);
                    sprintf(buffer, D_0012A658, seconds / 60, seconds % 60);
                    func_083578((short)func_081408(position), (short)position[6], buffer);
                }
            }
            index++;
        } while (index < D_001153D0.count);
    }
    func_0939E0(&D_001153D0);
}
