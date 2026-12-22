/* RAC5 role
 * Symbol: func_0D76C8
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
 * Evidence: func_1354B0 returns the localized strings, func_0B0708 loads the
 *   layout box of each element and func_0AC790 prints centered text.
 *   D_00219140 holds the list header with the row count and the selected row,
 *   D_002191E8 remembers the last selected entry. The name of the menu page
 *   and the meaning of the detail value are not proven.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0D76C8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0D76C8 */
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

extern unsigned char *D_002082AC;
extern MenuListHeader D_00219140;
extern MenuEntry *D_002191E8;
extern MenuCache D_003427F0;
extern char D_00210D30[];
extern char D_00229408[];
extern char D_00229418[];

extern void func_0AE4B0(short x, short y, short right, short bottom, u32 color);
extern int func_0B0658(u32 id, int enable);
extern void func_0B0AA8(int id, u32 mask, float value);
extern int func_0B0708(u32 id, void *out, float zero);
extern int func_0AA680(u16 *position);
extern int func_0AA6B0(u16 *position);
extern char *func_1354B0(u32 id);
extern void func_0AC790(short x, short y, const char *text);
extern void func_0ACA48(float xscale, float yscale, short x, short y, const char *text);
extern MenuEntry *func_0BC468(MenuListHeader *list);
extern MenuEntry *func_0BC498(MenuListHeader *list, u32 index);
extern void func_0BC4C0(MenuListHeader *list);
extern void func_0AD4C8(MenuCache *cache);
extern void func_0AD500(MenuCache *cache);
extern u32 func_0B4B18(char *resource);
extern void func_0AAC90(u32 texture);
extern void func_0AACA0(u32 color);
extern void func_0AB8C0(short x, short y, const char *text);
extern void func_0B1400(int id, int count, int x, int y, float xscale, float yscale,
                        u32 color, float u, float v);
extern u32 func_1FF5F0(float value);
extern int sprintf(char *dest, const char *format, ...);

void func_0D76C8(void)
{
    u16 position[8];
    char buffer[256];
    float scale;
    MenuEntry *entry;
    u32 index;
    int top;
    int bottom;

    func_0AE4B0(0, 0, 0x1E0, 0x110, 0xFF000000u);
    func_0B0658(0x513, 0);
    func_0B0AA8(0x27, 0xFFFFFFFFu, 0.0f);
    func_0B0658(0x513, 1);

    func_0B0708(0x142, position, 0.0f);
    func_0AC790((short)func_0AA680(position), (short)position[6], func_1354B0(0x2AB));

    func_0B0708(0x138, position, 0.0f);
    func_0AC790((short)func_0AA680(position), (short)position[6], func_1354B0(0x1BD));

    func_0B0708(0x143, position, 0.0f);
    func_0AC790((short)func_0AA680(position), (short)position[6], func_1354B0(0x223));

    func_0B0708(0x135, position, 0.0f);
    scale = 1.0f;
    if (*(int *)(D_002082AC + 0x3C) == 2)
        scale = 0.9f;
    func_0ACA48(scale, scale, (short)func_0AA680(position), (short)position[6], func_1354B0(0x2AE));

    entry = func_0BC468(&D_00219140);
    if (entry != 0) {
        D_003427F0.selected_name = func_1354B0(entry->name_id);
        if (D_002191E8 != entry) {
            func_0AD4C8(&D_003427F0);
            D_002191E8 = entry;
        }
        func_0AD500(&D_003427F0);
        func_0B0708(0x13D, position, 0.0f);
        sprintf(buffer, func_1354B0(0x2AF), entry->detail);
        func_0AC790((short)func_0AA680(position), (short)position[6], buffer);
    }

    func_0B0708(0x136, position, 0.0f);
    top = func_0AA680(position);
    func_0B0708(D_00219140.selected + 0x13E, position, 0.0f);
    bottom = func_0AA6B0(position);
    func_0AAC90(func_0B4B18(D_00210D30));
    func_0B1400(0x513, 5, top, bottom + 3, 1.0f, 1.0f, 0xFFFFFFFFu, 0.0f, 0.0f);

    index = 0;
    if (D_00219140.count != 0) {
        do {
            MenuEntry *row = func_0BC498(&D_00219140, index);

            if (row != 0) {
                u32 elapsed;

                func_0B0708(index + 0x13E, position, 0.0f);
                elapsed = row->elapsed;
                func_0AACA0(0xFFFFFFFFu);
                if (elapsed == 0) {
                    sprintf(buffer, D_00229408, func_1354B0(0x2B0));
                    func_0AB8C0((short)position[0], (short)position[6], buffer);
                } else {
                    u32 seconds = func_1FF5F0((float)elapsed * 0.033333335f);
                    sprintf(buffer, D_00229418, seconds / 60, seconds % 60);
                    func_0AC790((short)func_0AA680(position), (short)position[6], buffer);
                }
            }
            index++;
        } while (index < D_00219140.count);
    }
    func_0BC4C0(&D_00219140);
}
