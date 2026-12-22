/* RAC5 role
 * Symbol: func_0AD5E8
 * Name: BuildItemSelectMenu
 * Kind: descriptive
 * Subsystem: Menus / Item list
 * Confidence: medium
 * Behavior: Initializes the menu object and its layout, then adds thirteen
 *   rows of four cells taken from an id table. A row whose id passes the
 *   lookup shows four texts with their colours and its position is remembered
 *   when the id is the current one; other rows show a placeholder text in a
 *   pale colour. A second pass greys out the four cells of every unavailable
 *   row, and the remembered row is selected.
 * Evidence: The ids come from D_001C8A70, availability from func_024578 with
 *   type 0x82, and the current id from the state record D_001E4410 at 0x5D0.
 *   func_000140 and func_000108 give the text and colour of a cell. Which
 *   items the ids stand for is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0AD5E8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0AD5E8 */
typedef unsigned int u32;

typedef struct {
    short first;
    short pad_02;
    unsigned short second;
    short pad_06;
    unsigned short third;
    short pad_0a;
    unsigned short fourth;
    short pad_0e;
} UiSamples;

typedef struct {
    u32 unused[5];
    u32 flags;
} MenuObject;

typedef struct {
    char unused[0x5d0];
    int current_id;
} MenuState;

extern MenuObject D_00276F90;
extern char D_001AC058[];
extern int D_001C8A70[];
extern MenuState D_001E4410;

extern int func_0A7B60(void *menu, const void *source, int size, int zero);
extern int func_09BE08(int id, void *out, float zero);
extern int func_0A7EB8(void *menu, int a, int b, int c, int d);
extern int func_0A7EA0(void *menu, int first, int second);
extern int func_0A79C0(void *menu, u32 first, u32 second);
extern int func_0A7FF0(void *menu, void *samples, int a, int b, int c);
extern int func_0A7AA0(void *menu, int a, int b);
extern void *func_024578(int type, u32 value);
extern u32 *func_0005D8(int id);
extern u32 *func_0005B0(int id);
extern int func_0A8030(void *menu, void *items, void *data, int id, int zero);
extern u32 func_000140(u32 item, int slot);
extern u32 func_000108(u32 item);
extern int func_0A8148(void *menu, u32 item, int zero, u32 text,
                        u32 first, int second, int other, u32 attr);
extern int func_0A8098(void *menu);
extern int func_0A7C38(void *menu);
extern int func_0A78C8(void *menu, int row, int slot, u32 red, u32 green, u32 blue);
extern int func_0A79D0(void *menu, int selected);

#define MENU (&D_00276F90)

void func_0AD5E8(void)
{
    UiSamples samples;
    MenuState *state = &D_001E4410;
    unsigned int index2;
    unsigned int index;
    int selected = 0;
    float zero = 0.0f;

    func_0A7B60(MENU, D_001AC058, 0x1000, 0);
    func_09BE08(0x151, &samples, zero);
    func_0A7EB8(MENU, samples.first, (short)samples.second,
                 (short)samples.third, (short)samples.fourth);
    func_0A7EA0(MENU, 0x144, 0x14e);
    func_0A79C0(MENU, 0x40602020u, 0xffb07050u);
    func_09BE08(0x153, &samples, zero);
    func_0A7FF0(MENU, &samples, 1, 1, 1);
    func_0A7AA0(MENU, 1, 1);

    index = 1;
    do {
        int id = D_001C8A70[index - 1];
        int row = index - 1;
        if (func_024578(0x82, ((u32)id - 1u) & 0xffu)) {
            u32 *data = func_0005D8(id);
            u32 *items = func_0005B0(id);
            u32 text;
            u32 attr;

            if (state->current_id == id)
                selected = row;
            func_0A8030(MENU, items, data, id, 0);

            text = func_000140(items[0], 0);
            attr = func_000108(items[0]);
            func_0A8148(MENU, data[0], 0, text, 0x144, 0x14e, 0, attr);

            text = func_000140(items[1], 1);
            attr = func_000108(items[1]);
            func_0A8148(MENU, data[0], 0, text, 0xffffffffu, 0x14b, 0, attr);

            text = func_000140(items[2], 2);
            attr = func_000108(items[2]);
            func_0A8148(MENU, data[0], 0, text, 0xffffffffu, 0x14d, 0, attr);

            text = func_000140(items[3], 3);
            attr = func_000108(items[3]);
            func_0A8148(MENU, data[0], 0, text, 0xffffffffu, 0x14c, 0, attr);
            func_0A8098(MENU);
        } else {
            func_0A8030(MENU, 0, 0, 0, 0);
            func_0A8148(MENU, 0x2c6, 0, 0x47, 0x144, 0x14e, 0, 0x66ffffffu);
            func_0A8148(MENU, 0x2c6, 0, 0x47, 0xffffffffu, 0x14b, 0, 0x66ffffffu);
            func_0A8148(MENU, 0x2c6, 0, 0x47, 0xffffffffu, 0x14d, 0, 0x66ffffffu);
            func_0A8148(MENU, 0x2c6, 0, 0x47, 0xffffffffu, 0x14c, 0, 0x66ffffffu);
            func_0A8098(MENU);
        }
        ++index;
    } while (index < 14u);

    MENU->flags |= 0x10u;
    func_0A7C38(MENU);

    index2 = 1;
    do {
        int row = index2 - 1;
        if (!func_024578(0x82, ((u32)D_001C8A70[row] - 1u) & 0xffu)) {
            ((int (*)(void *menu, int row, int slot, u32 red, u32 green, u32 blue, int zero))func_0A78C8)(MENU, row, 0, 0xff808080u, 0xff808080u, 0xff808080u, 0);
            ((int (*)(void *menu, int row, int slot, u32 red, u32 green, u32 blue, int zero))func_0A78C8)(MENU, row, 1, 0xff808080u, 0xff808080u, 0xff808080u, 0);
            ((int (*)(void *menu, int row, int slot, u32 red, u32 green, u32 blue, int zero))func_0A78C8)(MENU, row, 2, 0xff808080u, 0xff808080u, 0xff808080u, 0);
            ((int (*)(void *menu, int row, int slot, u32 red, u32 green, u32 blue, int zero))func_0A78C8)(MENU, row, 3, 0xff808080u, 0xff808080u, 0xff808080u, 0);
        }
        ++index2;
    } while (index2 < 14u);
    func_0A79D0(MENU, selected);
}
