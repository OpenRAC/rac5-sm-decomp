/* RAC5 role
 * Symbol: func_11AA58
 * Name: DrawFiveColumnResults
 * Kind: descriptive
 * Subsystem: HUD / Multiplayer results
 * Confidence: high
 * Behavior: Draws a results panel: six rows with a background bar and a
 *   localized caption, then up to four players with their name and five
 *   numbers each, and one last text in column 6. Rows and cells take their
 *   place from layout records. Returns nothing.
 * Evidence: func_118900 and func_118A00 return the bounds of a row and of a
 *   cell, func_10E8A8 returns the text of a key, and sprintf formats the
 *   numbers with D_001C3108. The players are the entries of D_002D2410 with a
 *   name; the meaning of the five numbers is given only by the caption keys.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x11AA58; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x11AA58 */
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

extern Row D_002D2410[];
extern char D_001C3108[];
extern char D_002D2390[];

extern int func_09C2F0(unsigned int id, Rect *out, float value);
extern Rect func_118900(int row);
extern Rect func_118A00(int column, int row);
extern int func_096208(Rect *rect);
extern void func_098378(short x, short y, char *text);
extern void func_0974A8(short x, short y, char *text);
extern void func_097740(short x, short y, char *text, float xScale, float yScale);
extern void func_09A128(float xScale, float yScale, short left, short top, short right, short bottom,
                        unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3,
                        float zScale);
extern char *func_10E8A8(int id);
extern int sprintf(char *buffer, const char *format, ...);

#define DRAW_LABEL(row, id) \
    next = func_118900(row); \
    cell = next; \
    func_09A128(1.0f, 1.0f, panel.left, cell.top, panel.right, cell.bottom, \
                0x40401000, 0x40401000, 0x40401000, 0x40401000, 0.0f); \
    func_097740(cell.left, cell.bottom, func_10E8A8(id), 1.0f, 1.0f);

#define DRAW_NUMBER(column, field) \
    sprintf(text, D_001C3108, D_002D2410[i].field); \
    next = func_118A00(column, i); \
    cell = next; \
    func_0974A8(cell.left, cell.bottom, text);

void func_11AA58(void)
{
    Rect cell;
    Rect panel;
    Rect next;
    char text[32];
    unsigned int i;

    func_09C2F0(0x238, &panel, 0.0f);
    DRAW_LABEL(1, 0x28D)
    DRAW_LABEL(2, 0x28E)
    DRAW_LABEL(3, 0x25A)
    DRAW_LABEL(4, 0x25B)
    DRAW_LABEL(5, 0x25C)
    DRAW_LABEL(6, 0x25D)
    for (i = 0; i < 4; i++) {
        if (D_002D2410[i].name[0] != 0) {
            next = func_118A00(0, i);
            cell = next;
            func_098378(func_096208(&cell), cell.bottom, D_002D2410[i].name);
            DRAW_NUMBER(1, v_2C)
            DRAW_NUMBER(2, v_30)
            DRAW_NUMBER(3, v_0C)
            DRAW_NUMBER(4, v_10)
            DRAW_NUMBER(5, v_14)
        }
    }
    next = func_118A00(6, 0);
    cell = next;
    func_0974A8(cell.left, cell.bottom, D_002D2390);
}
