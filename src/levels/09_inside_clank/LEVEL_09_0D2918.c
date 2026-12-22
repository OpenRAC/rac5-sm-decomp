/* RAC5 role
 * Symbol: func_0D2918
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
 * Evidence: func_12B448 returns the localized strings, func_0AB9B8 loads the
 *   layout box of each element and func_0A7A40 prints centered text.
 *   D_001EEC40 holds the list header with the row count and the selected row,
 *   D_001EECE8 remembers the last selected entry. The name of the menu page
 *   and the meaning of the detail value are not proven.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0D2918; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0D2918 */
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

extern unsigned char *D_001DDDAC;
extern MenuListHeader D_001EEC40;
extern MenuEntry *D_001EECE8;
extern MenuCache D_00314670;
extern char D_001E6830[];
extern char D_001FE308[];
extern char D_001FE318[];

extern void func_0A9760(short x, short y, short right, short bottom, u32 color);
extern int func_0AB908(u32 id, int enable);
extern void func_0ABD58(int id, u32 mask, float value);
extern int func_0AB9B8(u32 id, void *out, float zero);
extern int func_0A5930(u16 *position);
extern int func_0A5960(u16 *position);
extern char *func_12B448(u32 id);
extern void func_0A7A40(short x, short y, const char *text);
extern void func_0A7CF8(float xscale, float yscale, short x, short y, const char *text);
extern MenuEntry *func_0B76B8(MenuListHeader *list);
extern MenuEntry *func_0B76E8(MenuListHeader *list, u32 index);
extern void func_0B7710(MenuListHeader *list);
extern void func_0A8778(MenuCache *cache);
extern void func_0A87B0(MenuCache *cache);
extern u32 func_0AFD68(char *resource);
extern void func_0A5F40(u32 texture);
extern void func_0A5F50(u32 color);
extern void func_0A6B70(short x, short y, const char *text);
extern void func_0AC6B0(int id, int count, int x, int y, float xscale, float yscale,
                        u32 color, float u, float v);
extern u32 func_1D50E0(float value);
extern int sprintf(char *dest, const char *format, ...);

void func_0D2918(void)
{
    u16 position[8];
    char buffer[256];
    float scale;
    MenuEntry *entry;
    u32 index;
    int top;
    int bottom;

    func_0A9760(0, 0, 0x1E0, 0x110, 0xFF000000u);
    func_0AB908(0x513, 0);
    func_0ABD58(0x27, 0xFFFFFFFFu, 0.0f);
    func_0AB908(0x513, 1);

    func_0AB9B8(0x142, position, 0.0f);
    func_0A7A40((short)func_0A5930(position), (short)position[6], func_12B448(0x2AB));

    func_0AB9B8(0x138, position, 0.0f);
    func_0A7A40((short)func_0A5930(position), (short)position[6], func_12B448(0x1BD));

    func_0AB9B8(0x143, position, 0.0f);
    func_0A7A40((short)func_0A5930(position), (short)position[6], func_12B448(0x223));

    func_0AB9B8(0x135, position, 0.0f);
    scale = 1.0f;
    if (*(int *)(D_001DDDAC + 0x3C) == 2)
        scale = 0.9f;
    func_0A7CF8(scale, scale, (short)func_0A5930(position), (short)position[6], func_12B448(0x2AE));

    entry = func_0B76B8(&D_001EEC40);
    if (entry != 0) {
        D_00314670.selected_name = func_12B448(entry->name_id);
        if (D_001EECE8 != entry) {
            func_0A8778(&D_00314670);
            D_001EECE8 = entry;
        }
        func_0A87B0(&D_00314670);
        func_0AB9B8(0x13D, position, 0.0f);
        sprintf(buffer, func_12B448(0x2AF), entry->detail);
        func_0A7A40((short)func_0A5930(position), (short)position[6], buffer);
    }

    func_0AB9B8(0x136, position, 0.0f);
    top = func_0A5930(position);
    func_0AB9B8(D_001EEC40.selected + 0x13E, position, 0.0f);
    bottom = func_0A5960(position);
    func_0A5F40(func_0AFD68(D_001E6830));
    func_0AC6B0(0x513, 5, top, bottom + 3, 1.0f, 1.0f, 0xFFFFFFFFu, 0.0f, 0.0f);

    index = 0;
    if (D_001EEC40.count != 0) {
        do {
            MenuEntry *row = func_0B76E8(&D_001EEC40, index);

            if (row != 0) {
                u32 elapsed;

                func_0AB9B8(index + 0x13E, position, 0.0f);
                elapsed = row->elapsed;
                func_0A5F50(0xFFFFFFFFu);
                if (elapsed == 0) {
                    sprintf(buffer, D_001FE308, func_12B448(0x2B0));
                    func_0A6B70((short)position[0], (short)position[6], buffer);
                } else {
                    u32 seconds = func_1D50E0((float)elapsed * 0.033333335f);
                    sprintf(buffer, D_001FE318, seconds / 60, seconds % 60);
                    func_0A7A40((short)func_0A5930(position), (short)position[6], buffer);
                }
            }
            index++;
        } while (index < D_001EEC40.count);
    }
    func_0B7710(&D_001EEC40);
}
