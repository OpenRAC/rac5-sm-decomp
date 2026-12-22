/* RAC5 role
 * Symbol: func_0C4638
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
 * Evidence: func_10F9D0 returns the localized strings, func_09C688 loads the
 *   layout box of each element and func_098710 prints centered text.
 *   D_001B3E70 holds the list header with the row count and the selected row,
 *   D_001B3F18 remembers the last selected entry. The name of the menu page
 *   and the meaning of the detail value are not proven.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0C4638; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0C4638 */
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

extern unsigned char *D_001A2C34;
extern MenuListHeader D_001B3E70;
extern MenuEntry *D_001B3F18;
extern MenuCache D_0027B0F0;
extern char D_001ABC30[];
extern char D_001CA7C8[];
extern char D_001CA7D8[];

extern void func_09A430(short x, short y, short right, short bottom, u32 color);
extern int func_09C5D8(u32 id, int enable);
extern void func_09CA28(int id, u32 mask, float value);
extern int func_09C688(u32 id, void *out, float zero);
extern int func_0965A0(u16 *position);
extern int func_0965D0(u16 *position);
extern char *func_10F9D0(u32 id);
extern void func_098710(short x, short y, const char *text);
extern void func_0989C8(float xscale, float yscale, short x, short y, const char *text);
extern MenuEntry *func_0A8D30(MenuListHeader *list);
extern MenuEntry *func_0A8D60(MenuListHeader *list, u32 index);
extern void func_0A8D88(MenuListHeader *list);
extern void func_099448(MenuCache *cache);
extern void func_099480(MenuCache *cache);
extern u32 func_0A0CB0(char *resource);
extern void func_096BE0(u32 texture);
extern void func_096BF0(u32 color);
extern void func_097840(short x, short y, const char *text);
extern void func_09D380(int id, int count, int x, int y, float xscale, float yscale,
                        u32 color, float u, float v);
extern u32 func_197EE0(float value);
extern int sprintf(char *dest, const char *format, ...);

void func_0C4638(void)
{
    u16 position[8];
    char buffer[256];
    float scale;
    MenuEntry *entry;
    u32 index;
    int top;
    int bottom;

    func_09A430(0, 0, 0x1E0, 0x110, 0xFF000000u);
    func_09C5D8(0x513, 0);
    func_09CA28(0x27, 0xFFFFFFFFu, 0.0f);
    func_09C5D8(0x513, 1);

    func_09C688(0x142, position, 0.0f);
    func_098710((short)func_0965A0(position), (short)position[6], func_10F9D0(0x2AB));

    func_09C688(0x138, position, 0.0f);
    func_098710((short)func_0965A0(position), (short)position[6], func_10F9D0(0x1BD));

    func_09C688(0x143, position, 0.0f);
    func_098710((short)func_0965A0(position), (short)position[6], func_10F9D0(0x223));

    func_09C688(0x135, position, 0.0f);
    scale = 1.0f;
    if (*(int *)(D_001A2C34 + 0x3C) == 2)
        scale = 0.9f;
    func_0989C8(scale, scale, (short)func_0965A0(position), (short)position[6], func_10F9D0(0x2AE));

    entry = func_0A8D30(&D_001B3E70);
    if (entry != 0) {
        D_0027B0F0.selected_name = func_10F9D0(entry->name_id);
        if (D_001B3F18 != entry) {
            func_099448(&D_0027B0F0);
            D_001B3F18 = entry;
        }
        func_099480(&D_0027B0F0);
        func_09C688(0x13D, position, 0.0f);
        sprintf(buffer, func_10F9D0(0x2AF), entry->detail);
        func_098710((short)func_0965A0(position), (short)position[6], buffer);
    }

    func_09C688(0x136, position, 0.0f);
    top = func_0965A0(position);
    func_09C688(D_001B3E70.selected + 0x13E, position, 0.0f);
    bottom = func_0965D0(position);
    func_096BE0(func_0A0CB0(D_001ABC30));
    func_09D380(0x513, 5, top, bottom + 3, 1.0f, 1.0f, 0xFFFFFFFFu, 0.0f, 0.0f);

    index = 0;
    if (D_001B3E70.count != 0) {
        do {
            MenuEntry *row = func_0A8D60(&D_001B3E70, index);

            if (row != 0) {
                u32 elapsed;

                func_09C688(index + 0x13E, position, 0.0f);
                elapsed = row->elapsed;
                func_096BF0(0xFFFFFFFFu);
                if (elapsed == 0) {
                    sprintf(buffer, D_001CA7C8, func_10F9D0(0x2B0));
                    func_097840((short)position[0], (short)position[6], buffer);
                } else {
                    u32 seconds = func_197EE0((float)elapsed * 0.033333335f);
                    sprintf(buffer, D_001CA7D8, seconds / 60, seconds % 60);
                    func_098710((short)func_0965A0(position), (short)position[6], buffer);
                }
            }
            index++;
        } while (index < D_001B3E70.count);
    }
    func_0A8D88(&D_001B3E70);
}
