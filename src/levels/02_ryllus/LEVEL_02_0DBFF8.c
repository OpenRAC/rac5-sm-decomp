/* RAC5 role
 * Symbol: func_0DBFF8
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
 * Evidence: func_138860 returns the localized strings, func_0B5018 loads the
 *   layout box of each element and func_0B10A0 prints centered text.
 *   D_00219E00 holds the list header with the row count and the selected row,
 *   D_00219EA8 remembers the last selected entry. The name of the menu page
 *   and the meaning of the detail value are not proven.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0DBFF8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0DBFF8 */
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

extern unsigned char *D_00208C2C;
extern MenuListHeader D_00219E00;
extern MenuEntry *D_00219EA8;
extern MenuCache D_003443F0;
extern char D_002119F0[];
extern char D_00229688[];
extern char D_00229698[];

extern void func_0B2DC0(short x, short y, short right, short bottom, u32 color);
extern int func_0B4F68(u32 id, int enable);
extern void func_0B53B8(int id, u32 mask, float value);
extern int func_0B5018(u32 id, void *out, float zero);
extern int func_0AEF90(u16 *position);
extern int func_0AEFC0(u16 *position);
extern char *func_138860(u32 id);
extern void func_0B10A0(short x, short y, const char *text);
extern void func_0B1358(float xscale, float yscale, short x, short y, const char *text);
extern MenuEntry *func_0C0D18(MenuListHeader *list);
extern MenuEntry *func_0C0D48(MenuListHeader *list, u32 index);
extern void func_0C0D70(MenuListHeader *list);
extern void func_0B1DD8(MenuCache *cache);
extern void func_0B1E10(MenuCache *cache);
extern u32 func_0B93C8(char *resource);
extern void func_0AF5A0(u32 texture);
extern void func_0AF5B0(u32 color);
extern void func_0B01D0(short x, short y, const char *text);
extern void func_0B5D10(int id, int count, int x, int y, float xscale, float yscale,
                        u32 color, float u, float v);
extern u32 func_1FFF10(float value);
extern int sprintf(char *dest, const char *format, ...);

void func_0DBFF8(void)
{
    u16 position[8];
    char buffer[256];
    float scale;
    MenuEntry *entry;
    u32 index;
    int top;
    int bottom;

    func_0B2DC0(0, 0, 0x1E0, 0x110, 0xFF000000u);
    func_0B4F68(0x513, 0);
    func_0B53B8(0x27, 0xFFFFFFFFu, 0.0f);
    func_0B4F68(0x513, 1);

    func_0B5018(0x142, position, 0.0f);
    func_0B10A0((short)func_0AEF90(position), (short)position[6], func_138860(0x2AB));

    func_0B5018(0x138, position, 0.0f);
    func_0B10A0((short)func_0AEF90(position), (short)position[6], func_138860(0x1BD));

    func_0B5018(0x143, position, 0.0f);
    func_0B10A0((short)func_0AEF90(position), (short)position[6], func_138860(0x223));

    func_0B5018(0x135, position, 0.0f);
    scale = 1.0f;
    if (*(int *)(D_00208C2C + 0x3C) == 2)
        scale = 0.9f;
    func_0B1358(scale, scale, (short)func_0AEF90(position), (short)position[6], func_138860(0x2AE));

    entry = func_0C0D18(&D_00219E00);
    if (entry != 0) {
        D_003443F0.selected_name = func_138860(entry->name_id);
        if (D_00219EA8 != entry) {
            func_0B1DD8(&D_003443F0);
            D_00219EA8 = entry;
        }
        func_0B1E10(&D_003443F0);
        func_0B5018(0x13D, position, 0.0f);
        sprintf(buffer, func_138860(0x2AF), entry->detail);
        func_0B10A0((short)func_0AEF90(position), (short)position[6], buffer);
    }

    func_0B5018(0x136, position, 0.0f);
    top = func_0AEF90(position);
    func_0B5018(D_00219E00.selected + 0x13E, position, 0.0f);
    bottom = func_0AEFC0(position);
    func_0AF5A0(func_0B93C8(D_002119F0));
    func_0B5D10(0x513, 5, top, bottom + 3, 1.0f, 1.0f, 0xFFFFFFFFu, 0.0f, 0.0f);

    index = 0;
    if (D_00219E00.count != 0) {
        do {
            MenuEntry *row = func_0C0D48(&D_00219E00, index);

            if (row != 0) {
                u32 elapsed;

                func_0B5018(index + 0x13E, position, 0.0f);
                elapsed = row->elapsed;
                func_0AF5B0(0xFFFFFFFFu);
                if (elapsed == 0) {
                    sprintf(buffer, D_00229688, func_138860(0x2B0));
                    func_0B01D0((short)position[0], (short)position[6], buffer);
                } else {
                    u32 seconds = func_1FFF10((float)elapsed * 0.033333335f);
                    sprintf(buffer, D_00229698, seconds / 60, seconds % 60);
                    func_0B10A0((short)func_0AEF90(position), (short)position[6], buffer);
                }
            }
            index++;
        } while (index < D_00219E00.count);
    }
    func_0C0D70(&D_00219E00);
}
