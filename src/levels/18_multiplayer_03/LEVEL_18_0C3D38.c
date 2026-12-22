/* RAC5 role
 * Symbol: func_0C3D38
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
 * Evidence: func_10DFE0 returns the localized strings, func_09BE08 loads the
 *   layout box of each element and func_097E90 prints centered text.
 *   D_001B4170 holds the list header with the row count and the selected row,
 *   D_001B4218 remembers the last selected entry. The name of the menu page
 *   and the meaning of the detail value are not proven.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0C3D38; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0C3D38 */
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

extern unsigned char *D_001A2F34;
extern MenuListHeader D_001B4170;
extern MenuEntry *D_001B4218;
extern MenuCache D_0027B2F0;
extern char D_001ABF30[];
extern char D_001CAB48[];
extern char D_001CAB58[];

extern void func_099BB0(short x, short y, short right, short bottom, u32 color);
extern int func_09BD58(u32 id, int enable);
extern void func_09C1A8(int id, u32 mask, float value);
extern int func_09BE08(u32 id, void *out, float zero);
extern int func_095D20(u16 *position);
extern int func_095D50(u16 *position);
extern char *func_10DFE0(u32 id);
extern void func_097E90(short x, short y, const char *text);
extern void func_098148(float xscale, float yscale, short x, short y, const char *text);
extern MenuEntry *func_0A8430(MenuListHeader *list);
extern MenuEntry *func_0A8460(MenuListHeader *list, u32 index);
extern void func_0A8488(MenuListHeader *list);
extern void func_098BC8(MenuCache *cache);
extern void func_098C00(MenuCache *cache);
extern u32 func_0A0430(char *resource);
extern void func_096360(u32 texture);
extern void func_096370(u32 color);
extern void func_096FC0(short x, short y, const char *text);
extern void func_09CB00(int id, int count, int x, int y, float xscale, float yscale,
                        u32 color, float u, float v);
extern u32 func_1981B8(float value);
extern int sprintf(char *dest, const char *format, ...);

void func_0C3D38(void)
{
    u16 position[8];
    char buffer[256];
    float scale;
    MenuEntry *entry;
    u32 index;
    int top;
    int bottom;

    func_099BB0(0, 0, 0x1E0, 0x110, 0xFF000000u);
    func_09BD58(0x513, 0);
    func_09C1A8(0x27, 0xFFFFFFFFu, 0.0f);
    func_09BD58(0x513, 1);

    func_09BE08(0x142, position, 0.0f);
    func_097E90((short)func_095D20(position), (short)position[6], func_10DFE0(0x2AB));

    func_09BE08(0x138, position, 0.0f);
    func_097E90((short)func_095D20(position), (short)position[6], func_10DFE0(0x1BD));

    func_09BE08(0x143, position, 0.0f);
    func_097E90((short)func_095D20(position), (short)position[6], func_10DFE0(0x223));

    func_09BE08(0x135, position, 0.0f);
    scale = 1.0f;
    if (*(int *)(D_001A2F34 + 0x3C) == 2)
        scale = 0.9f;
    func_098148(scale, scale, (short)func_095D20(position), (short)position[6], func_10DFE0(0x2AE));

    entry = func_0A8430(&D_001B4170);
    if (entry != 0) {
        D_0027B2F0.selected_name = func_10DFE0(entry->name_id);
        if (D_001B4218 != entry) {
            func_098BC8(&D_0027B2F0);
            D_001B4218 = entry;
        }
        func_098C00(&D_0027B2F0);
        func_09BE08(0x13D, position, 0.0f);
        sprintf(buffer, func_10DFE0(0x2AF), entry->detail);
        func_097E90((short)func_095D20(position), (short)position[6], buffer);
    }

    func_09BE08(0x136, position, 0.0f);
    top = func_095D20(position);
    func_09BE08(D_001B4170.selected + 0x13E, position, 0.0f);
    bottom = func_095D50(position);
    func_096360(func_0A0430(D_001ABF30));
    func_09CB00(0x513, 5, top, bottom + 3, 1.0f, 1.0f, 0xFFFFFFFFu, 0.0f, 0.0f);

    index = 0;
    if (D_001B4170.count != 0) {
        do {
            MenuEntry *row = func_0A8460(&D_001B4170, index);

            if (row != 0) {
                u32 elapsed;

                func_09BE08(index + 0x13E, position, 0.0f);
                elapsed = row->elapsed;
                func_096370(0xFFFFFFFFu);
                if (elapsed == 0) {
                    sprintf(buffer, D_001CAB48, func_10DFE0(0x2B0));
                    func_096FC0((short)position[0], (short)position[6], buffer);
                } else {
                    u32 seconds = func_1981B8((float)elapsed * 0.033333335f);
                    sprintf(buffer, D_001CAB58, seconds / 60, seconds % 60);
                    func_097E90((short)func_095D20(position), (short)position[6], buffer);
                }
            }
            index++;
        } while (index < D_001B4170.count);
    }
    func_0A8488(&D_001B4170);
}
