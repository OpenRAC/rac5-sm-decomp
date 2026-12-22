/* RAC5 role
 * Symbol: func_0C42A0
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
 * Evidence: func_10E8A8 returns the localized strings, func_09C2F0 loads the
 *   layout box of each element and func_098378 prints centered text.
 *   D_001A62F0 holds the list header with the row count and the selected row,
 *   D_001A6398 remembers the last selected entry. The name of the menu page
 *   and the meaning of the detail value are not proven.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0C42A0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0C42A0 */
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

extern unsigned char *D_001950B4;
extern MenuListHeader D_001A62F0;
extern MenuEntry *D_001A6398;
extern MenuCache D_0026C270;
extern char D_0019E0B0[];
extern char D_001BCA48[];
extern char D_001BCA58[];

extern void func_09A098(short x, short y, short right, short bottom, u32 color);
extern int func_09C240(u32 id, int enable);
extern void func_09C690(int id, u32 mask, float value);
extern int func_09C2F0(u32 id, void *out, float zero);
extern int func_096208(u16 *position);
extern int func_096238(u16 *position);
extern char *func_10E8A8(u32 id);
extern void func_098378(short x, short y, const char *text);
extern void func_098630(float xscale, float yscale, short x, short y, const char *text);
extern MenuEntry *func_0A8998(MenuListHeader *list);
extern MenuEntry *func_0A89C8(MenuListHeader *list, u32 index);
extern void func_0A89F0(MenuListHeader *list);
extern void func_0990B0(MenuCache *cache);
extern void func_0990E8(MenuCache *cache);
extern u32 func_0A0918(char *resource);
extern void func_096848(u32 texture);
extern void func_096858(u32 color);
extern void func_0974A8(short x, short y, const char *text);
extern void func_09CFE8(int id, int count, int x, int y, float xscale, float yscale,
                        u32 color, float u, float v);
extern u32 func_18A360(float value);
extern int sprintf(char *dest, const char *format, ...);

void func_0C42A0(void)
{
    u16 position[8];
    char buffer[256];
    float scale;
    MenuEntry *entry;
    u32 index;
    int top;
    int bottom;

    func_09A098(0, 0, 0x1E0, 0x110, 0xFF000000u);
    func_09C240(0x513, 0);
    func_09C690(0x27, 0xFFFFFFFFu, 0.0f);
    func_09C240(0x513, 1);

    func_09C2F0(0x142, position, 0.0f);
    func_098378((short)func_096208(position), (short)position[6], func_10E8A8(0x2AB));

    func_09C2F0(0x138, position, 0.0f);
    func_098378((short)func_096208(position), (short)position[6], func_10E8A8(0x1BD));

    func_09C2F0(0x143, position, 0.0f);
    func_098378((short)func_096208(position), (short)position[6], func_10E8A8(0x223));

    func_09C2F0(0x135, position, 0.0f);
    scale = 1.0f;
    if (*(int *)(D_001950B4 + 0x3C) == 2)
        scale = 0.9f;
    func_098630(scale, scale, (short)func_096208(position), (short)position[6], func_10E8A8(0x2AE));

    entry = func_0A8998(&D_001A62F0);
    if (entry != 0) {
        D_0026C270.selected_name = func_10E8A8(entry->name_id);
        if (D_001A6398 != entry) {
            func_0990B0(&D_0026C270);
            D_001A6398 = entry;
        }
        func_0990E8(&D_0026C270);
        func_09C2F0(0x13D, position, 0.0f);
        sprintf(buffer, func_10E8A8(0x2AF), entry->detail);
        func_098378((short)func_096208(position), (short)position[6], buffer);
    }

    func_09C2F0(0x136, position, 0.0f);
    top = func_096208(position);
    func_09C2F0(D_001A62F0.selected + 0x13E, position, 0.0f);
    bottom = func_096238(position);
    func_096848(func_0A0918(D_0019E0B0));
    func_09CFE8(0x513, 5, top, bottom + 3, 1.0f, 1.0f, 0xFFFFFFFFu, 0.0f, 0.0f);

    index = 0;
    if (D_001A62F0.count != 0) {
        do {
            MenuEntry *row = func_0A89C8(&D_001A62F0, index);

            if (row != 0) {
                u32 elapsed;

                func_09C2F0(index + 0x13E, position, 0.0f);
                elapsed = row->elapsed;
                func_096858(0xFFFFFFFFu);
                if (elapsed == 0) {
                    sprintf(buffer, D_001BCA48, func_10E8A8(0x2B0));
                    func_0974A8((short)position[0], (short)position[6], buffer);
                } else {
                    u32 seconds = func_18A360((float)elapsed * 0.033333335f);
                    sprintf(buffer, D_001BCA58, seconds / 60, seconds % 60);
                    func_098378((short)func_096208(position), (short)position[6], buffer);
                }
            }
            index++;
        } while (index < D_001A62F0.count);
    }
    func_0A89F0(&D_001A62F0);
}
