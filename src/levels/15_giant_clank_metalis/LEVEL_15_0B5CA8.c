/* RAC5 role
 * Symbol: func_0B5CA8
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
 * Evidence: func_0F1378 returns the localized strings, func_08EFD0 loads the
 *   layout box of each element and func_08B058 prints centered text.
 *   D_00159AC0 holds the list header with the row count and the selected row,
 *   D_00159B68 remembers the last selected entry. The name of the menu page
 *   and the meaning of the detail value are not proven.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0B5CA8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x0B5CA8 */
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

extern unsigned char *D_00148C2C;
extern MenuListHeader D_00159AC0;
extern MenuEntry *D_00159B68;
extern MenuCache D_00244730;
extern char D_001516B0[];
extern char D_00168E88[];
extern char D_00168E98[];

extern void func_08CD78(short x, short y, short right, short bottom, u32 color);
extern int func_08EF20(u32 id, int enable);
extern void func_08F370(int id, u32 mask, float value);
extern int func_08EFD0(u32 id, void *out, float zero);
extern int func_088F48(u16 *position);
extern int func_088F78(u16 *position);
extern char *func_0F1378(u32 id);
extern void func_08B058(short x, short y, const char *text);
extern void func_08B310(float xscale, float yscale, short x, short y, const char *text);
extern MenuEntry *func_09AA50(MenuListHeader *list);
extern MenuEntry *func_09AA80(MenuListHeader *list, u32 index);
extern void func_09AAA8(MenuListHeader *list);
extern void func_08BD90(MenuCache *cache);
extern void func_08BDC8(MenuCache *cache);
extern u32 func_093380(char *resource);
extern void func_089558(u32 texture);
extern void func_089568(u32 color);
extern void func_08A188(short x, short y, const char *text);
extern void func_08FCC8(int id, int count, int x, int y, float xscale, float yscale,
                        u32 color, float u, float v);
extern u32 func_13FF70(float value);
extern int sprintf(char *dest, const char *format, ...);

void func_0B5CA8(void)
{
    u16 position[8];
    char buffer[256];
    float scale;
    MenuEntry *entry;
    u32 index;
    int top;
    int bottom;

    func_08CD78(0, 0, 0x1E0, 0x110, 0xFF000000u);
    func_08EF20(0x513, 0);
    func_08F370(0x27, 0xFFFFFFFFu, 0.0f);
    func_08EF20(0x513, 1);

    func_08EFD0(0x142, position, 0.0f);
    func_08B058((short)func_088F48(position), (short)position[6], func_0F1378(0x2AB));

    func_08EFD0(0x138, position, 0.0f);
    func_08B058((short)func_088F48(position), (short)position[6], func_0F1378(0x1BD));

    func_08EFD0(0x143, position, 0.0f);
    func_08B058((short)func_088F48(position), (short)position[6], func_0F1378(0x223));

    func_08EFD0(0x135, position, 0.0f);
    scale = 1.0f;
    if (*(int *)(D_00148C2C + 0x3C) == 2)
        scale = 0.9f;
    func_08B310(scale, scale, (short)func_088F48(position), (short)position[6], func_0F1378(0x2AE));

    entry = func_09AA50(&D_00159AC0);
    if (entry != 0) {
        D_00244730.selected_name = func_0F1378(entry->name_id);
        if (D_00159B68 != entry) {
            func_08BD90(&D_00244730);
            D_00159B68 = entry;
        }
        func_08BDC8(&D_00244730);
        func_08EFD0(0x13D, position, 0.0f);
        sprintf(buffer, func_0F1378(0x2AF), entry->detail);
        func_08B058((short)func_088F48(position), (short)position[6], buffer);
    }

    func_08EFD0(0x136, position, 0.0f);
    top = func_088F48(position);
    func_08EFD0(D_00159AC0.selected + 0x13E, position, 0.0f);
    bottom = func_088F78(position);
    func_089558(func_093380(D_001516B0));
    func_08FCC8(0x513, 5, top, bottom + 3, 1.0f, 1.0f, 0xFFFFFFFFu, 0.0f, 0.0f);

    index = 0;
    if (D_00159AC0.count != 0) {
        do {
            MenuEntry *row = func_09AA80(&D_00159AC0, index);

            if (row != 0) {
                u32 elapsed;

                func_08EFD0(index + 0x13E, position, 0.0f);
                elapsed = row->elapsed;
                func_089568(0xFFFFFFFFu);
                if (elapsed == 0) {
                    sprintf(buffer, D_00168E88, func_0F1378(0x2B0));
                    func_08A188((short)position[0], (short)position[6], buffer);
                } else {
                    u32 seconds = func_13FF70((float)elapsed * 0.033333335f);
                    sprintf(buffer, D_00168E98, seconds / 60, seconds % 60);
                    func_08B058((short)func_088F48(position), (short)position[6], buffer);
                }
            }
            index++;
        } while (index < D_00159AC0.count);
    }
    func_09AAA8(&D_00159AC0);
}
