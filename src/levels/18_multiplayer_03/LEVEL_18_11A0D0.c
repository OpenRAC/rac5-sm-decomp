/* RAC5 role
 * Symbol: func_11A0D0
 * Name: DrawFiveColumnResults
 * Kind: descriptive
 * Subsystem: HUD / Multiplayer results
 * Confidence: high
 * Behavior: Draws a results panel: six rows with a background bar and a
 *   localized caption, then up to four players with their name and five
 *   numbers each, and one last text in column 6. Rows and cells take their
 *   place from layout records. Returns nothing.
 * Evidence: func_117F78 and func_118078 return the bounds of a row and of a
 *   cell, func_10DFE0 returns the text of a key, and sprintf formats the
 *   numbers with D_001D1208. The players are the entries of D_002E1490 with a
 *   name; the meaning of the five numbers is given only by the caption keys.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x11A0D0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x11A0D0 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

typedef struct {
    char pad_00[0x0C];
    int v_0C;
    int v_10;
    int v_14;
    char pad_18[0x14];
    int v_2C;
    int v_30;
    char pad_34[0x0C];
    char name[0x80];
} Row;

extern Row D_002E1490[];
extern char D_001D1208[];
extern char D_002E1410[];

extern int func_09BE08(unsigned int id, Rect *out, float value);
extern Rect func_117F78(int row);
extern Rect func_118078(int column, int row);
extern int func_095D20(Rect *rect);
extern void func_097E90(short x, short y, char *text);
extern void func_096FC0(short x, short y, char *text);
extern void func_097258(short x, short y, char *text, float xScale, float yScale);
extern void func_099C40(float xScale, float yScale, short left, short top, short right, short bottom,
                        unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3,
                        float zScale);
extern char *func_10DFE0(int id);
extern int sprintf(char *buffer, const char *format, ...);

#define DRAW_LABEL(row, id) \
    next = func_117F78(row); \
    cell = next; \
    func_099C40(1.0f, 1.0f, panel.left, cell.top, panel.right, cell.bottom, \
                0x40401000, 0x40401000, 0x40401000, 0x40401000, 0.0f); \
    func_097258(cell.left, cell.bottom, func_10DFE0(id), 1.0f, 1.0f);

#define DRAW_NUMBER(column, field) \
    sprintf(text, D_001D1208, D_002E1490[i].field); \
    next = func_118078(column, i); \
    cell = next; \
    func_096FC0(cell.left, cell.bottom, text);

void func_11A0D0(void)
{
    Rect cell;
    Rect panel;
    Rect next;
    char text[32];
    unsigned int i;

    func_09BE08(0x238, &panel, 0.0f);
    DRAW_LABEL(1, 0x28D)
    DRAW_LABEL(2, 0x28E)
    DRAW_LABEL(3, 0x25A)
    DRAW_LABEL(4, 0x25B)
    DRAW_LABEL(5, 0x25C)
    DRAW_LABEL(6, 0x25D)
    for (i = 0; i < 4; i++) {
        if (D_002E1490[i].name[0] != 0) {
            next = func_118078(0, i);
            cell = next;
            func_097E90(func_095D20(&cell), cell.bottom, D_002E1490[i].name);
            DRAW_NUMBER(1, v_2C)
            DRAW_NUMBER(2, v_30)
            DRAW_NUMBER(3, v_0C)
            DRAW_NUMBER(4, v_10)
            DRAW_NUMBER(5, v_14)
        }
    }
    next = func_118078(6, 0);
    cell = next;
    func_096FC0(cell.left, cell.bottom, D_002E1410);
}
