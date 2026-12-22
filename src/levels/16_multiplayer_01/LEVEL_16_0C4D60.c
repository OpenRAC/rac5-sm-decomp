/* RAC5 role
 * Symbol: func_0C4D60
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
 * Evidence: func_10F330 returns the localized strings, func_09CDF8 loads the
 *   layout box of each element and func_098E80 prints centered text.
 *   D_001B2CF0 holds the list header with the row count and the selected row,
 *   D_001B2D98 remembers the last selected entry. The name of the menu page
 *   and the meaning of the detail value are not proven.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0C4D60; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0C4D60 */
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

extern unsigned char *D_001A1AB4;
extern MenuListHeader D_001B2CF0;
extern MenuEntry *D_001B2D98;
extern MenuCache D_0027AF70;
extern char D_001AAAB0[];
extern char D_001C95C8[];
extern char D_001C95D8[];

extern void func_09ABA0(short x, short y, short right, short bottom, u32 color);
extern int func_09CD48(u32 id, int enable);
extern void func_09D198(int id, u32 mask, float value);
extern int func_09CDF8(u32 id, void *out, float zero);
extern int func_096D10(u16 *position);
extern int func_096D40(u16 *position);
extern char *func_10F330(u32 id);
extern void func_098E80(short x, short y, const char *text);
extern void func_099138(float xscale, float yscale, short x, short y, const char *text);
extern MenuEntry *func_0A9458(MenuListHeader *list);
extern MenuEntry *func_0A9488(MenuListHeader *list, u32 index);
extern void func_0A94B0(MenuListHeader *list);
extern void func_099BB8(MenuCache *cache);
extern void func_099BF0(MenuCache *cache);
extern u32 func_0A1420(char *resource);
extern void func_097350(u32 texture);
extern void func_097360(u32 color);
extern void func_097FB0(short x, short y, const char *text);
extern void func_09DAF0(int id, int count, int x, int y, float xscale, float yscale,
                        u32 color, float u, float v);
extern u32 func_196D18(float value);
extern int sprintf(char *dest, const char *format, ...);

void func_0C4D60(void)
{
    u16 position[8];
    char buffer[256];
    float scale;
    MenuEntry *entry;
    u32 index;
    int top;
    int bottom;

    func_09ABA0(0, 0, 0x1E0, 0x110, 0xFF000000u);
    func_09CD48(0x513, 0);
    func_09D198(0x27, 0xFFFFFFFFu, 0.0f);
    func_09CD48(0x513, 1);

    func_09CDF8(0x142, position, 0.0f);
    func_098E80((short)func_096D10(position), (short)position[6], func_10F330(0x2AB));

    func_09CDF8(0x138, position, 0.0f);
    func_098E80((short)func_096D10(position), (short)position[6], func_10F330(0x1BD));

    func_09CDF8(0x143, position, 0.0f);
    func_098E80((short)func_096D10(position), (short)position[6], func_10F330(0x223));

    func_09CDF8(0x135, position, 0.0f);
    scale = 1.0f;
    if (*(int *)(D_001A1AB4 + 0x3C) == 2)
        scale = 0.9f;
    func_099138(scale, scale, (short)func_096D10(position), (short)position[6], func_10F330(0x2AE));

    entry = func_0A9458(&D_001B2CF0);
    if (entry != 0) {
        D_0027AF70.selected_name = func_10F330(entry->name_id);
        if (D_001B2D98 != entry) {
            func_099BB8(&D_0027AF70);
            D_001B2D98 = entry;
        }
        func_099BF0(&D_0027AF70);
        func_09CDF8(0x13D, position, 0.0f);
        sprintf(buffer, func_10F330(0x2AF), entry->detail);
        func_098E80((short)func_096D10(position), (short)position[6], buffer);
    }

    func_09CDF8(0x136, position, 0.0f);
    top = func_096D10(position);
    func_09CDF8(D_001B2CF0.selected + 0x13E, position, 0.0f);
    bottom = func_096D40(position);
    func_097350(func_0A1420(D_001AAAB0));
    func_09DAF0(0x513, 5, top, bottom + 3, 1.0f, 1.0f, 0xFFFFFFFFu, 0.0f, 0.0f);

    index = 0;
    if (D_001B2CF0.count != 0) {
        do {
            MenuEntry *row = func_0A9488(&D_001B2CF0, index);

            if (row != 0) {
                u32 elapsed;

                func_09CDF8(index + 0x13E, position, 0.0f);
                elapsed = row->elapsed;
                func_097360(0xFFFFFFFFu);
                if (elapsed == 0) {
                    sprintf(buffer, D_001C95C8, func_10F330(0x2B0));
                    func_097FB0((short)position[0], (short)position[6], buffer);
                } else {
                    u32 seconds = func_196D18((float)elapsed * 0.033333335f);
                    sprintf(buffer, D_001C95D8, seconds / 60, seconds % 60);
                    func_098E80((short)func_096D10(position), (short)position[6], buffer);
                }
            }
            index++;
        } while (index < D_001B2CF0.count);
    }
    func_0A94B0(&D_001B2CF0);
}
