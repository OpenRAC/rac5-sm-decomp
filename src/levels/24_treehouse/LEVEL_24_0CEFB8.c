/* RAC5 role
 * Symbol: func_0CEFB8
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
 * Evidence: func_127FB0 returns the localized strings, func_0A7F80 loads the
 *   layout box of each element and func_0A4008 prints centered text.
 *   D_001D5AC0 holds the list header with the row count and the selected row,
 *   D_001D5B68 remembers the last selected entry. The name of the menu page
 *   and the meaning of the detail value are not proven.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0CEFB8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0CEFB8 */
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

extern unsigned char *D_001C4C2C;
extern MenuListHeader D_001D5AC0;
extern MenuEntry *D_001D5B68;
extern MenuCache D_002F8DB0;
extern char D_001CD6B0[];
extern char D_001E5488[];
extern char D_001E5498[];

extern void func_0A5D28(short x, short y, short right, short bottom, u32 color);
extern int func_0A7ED0(u32 id, int enable);
extern void func_0A8320(int id, u32 mask, float value);
extern int func_0A7F80(u32 id, void *out, float zero);
extern int func_0A1EF8(u16 *position);
extern int func_0A1F28(u16 *position);
extern char *func_127FB0(u32 id);
extern void func_0A4008(short x, short y, const char *text);
extern void func_0A42C0(float xscale, float yscale, short x, short y, const char *text);
extern MenuEntry *func_0B3C98(MenuListHeader *list);
extern MenuEntry *func_0B3CC8(MenuListHeader *list, u32 index);
extern void func_0B3CF0(MenuListHeader *list);
extern void func_0A4D40(MenuCache *cache);
extern void func_0A4D78(MenuCache *cache);
extern u32 func_0AC330(char *resource);
extern void func_0A2508(u32 texture);
extern void func_0A2518(u32 color);
extern void func_0A3138(short x, short y, const char *text);
extern void func_0A8C78(int id, int count, int x, int y, float xscale, float yscale,
                        u32 color, float u, float v);
extern u32 func_1BBF50(float value);
extern int sprintf(char *dest, const char *format, ...);

void func_0CEFB8(void)
{
    u16 position[8];
    char buffer[256];
    float scale;
    MenuEntry *entry;
    u32 index;
    int top;
    int bottom;

    func_0A5D28(0, 0, 0x1E0, 0x110, 0xFF000000u);
    func_0A7ED0(0x513, 0);
    func_0A8320(0x27, 0xFFFFFFFFu, 0.0f);
    func_0A7ED0(0x513, 1);

    func_0A7F80(0x142, position, 0.0f);
    func_0A4008((short)func_0A1EF8(position), (short)position[6], func_127FB0(0x2AB));

    func_0A7F80(0x138, position, 0.0f);
    func_0A4008((short)func_0A1EF8(position), (short)position[6], func_127FB0(0x1BD));

    func_0A7F80(0x143, position, 0.0f);
    func_0A4008((short)func_0A1EF8(position), (short)position[6], func_127FB0(0x223));

    func_0A7F80(0x135, position, 0.0f);
    scale = 1.0f;
    if (*(int *)(D_001C4C2C + 0x3C) == 2)
        scale = 0.9f;
    func_0A42C0(scale, scale, (short)func_0A1EF8(position), (short)position[6], func_127FB0(0x2AE));

    entry = func_0B3C98(&D_001D5AC0);
    if (entry != 0) {
        D_002F8DB0.selected_name = func_127FB0(entry->name_id);
        if (D_001D5B68 != entry) {
            func_0A4D40(&D_002F8DB0);
            D_001D5B68 = entry;
        }
        func_0A4D78(&D_002F8DB0);
        func_0A7F80(0x13D, position, 0.0f);
        sprintf(buffer, func_127FB0(0x2AF), entry->detail);
        func_0A4008((short)func_0A1EF8(position), (short)position[6], buffer);
    }

    func_0A7F80(0x136, position, 0.0f);
    top = func_0A1EF8(position);
    func_0A7F80(D_001D5AC0.selected + 0x13E, position, 0.0f);
    bottom = func_0A1F28(position);
    func_0A2508(func_0AC330(D_001CD6B0));
    func_0A8C78(0x513, 5, top, bottom + 3, 1.0f, 1.0f, 0xFFFFFFFFu, 0.0f, 0.0f);

    index = 0;
    if (D_001D5AC0.count != 0) {
        do {
            MenuEntry *row = func_0B3CC8(&D_001D5AC0, index);

            if (row != 0) {
                u32 elapsed;

                func_0A7F80(index + 0x13E, position, 0.0f);
                elapsed = row->elapsed;
                func_0A2518(0xFFFFFFFFu);
                if (elapsed == 0) {
                    sprintf(buffer, D_001E5488, func_127FB0(0x2B0));
                    func_0A3138((short)position[0], (short)position[6], buffer);
                } else {
                    u32 seconds = func_1BBF50((float)elapsed * 0.033333335f);
                    sprintf(buffer, D_001E5498, seconds / 60, seconds % 60);
                    func_0A4008((short)func_0A1EF8(position), (short)position[6], buffer);
                }
            }
            index++;
        } while (index < D_001D5AC0.count);
    }
    func_0B3CF0(&D_001D5AC0);
}
