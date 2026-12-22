/* RAC5 role
 * Symbol: func_11BA50
 * Name: DrawFiveColumnResults
 * Kind: descriptive
 * Subsystem: HUD / Multiplayer results
 * Confidence: high
 * Behavior: Draws a results panel: six rows with a background bar and a
 *   localized caption, then up to four players with their name and five
 *   numbers each, and one last text in column 6. Rows and cells take their
 *   place from layout records. Returns nothing.
 * Evidence: func_1198F8 and func_1199F8 return the bounds of a row and of a
 *   cell, func_10F9D0 returns the text of a key, and sprintf formats the
 *   numbers with D_001D0E88. The players are the entries of D_002E1290 with a
 *   name; the meaning of the five numbers is given only by the caption keys.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x11BA50; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x11BA50 */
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

extern Row D_002E1290[];
extern char D_001D0E88[];
extern char D_002E1210[];

extern int func_09C688(unsigned int id, Rect *out, float value);
extern Rect func_1198F8(int row);
extern Rect func_1199F8(int column, int row);
extern int func_0965A0(Rect *rect);
extern void func_098710(short x, short y, char *text);
extern void func_097840(short x, short y, char *text);
extern void func_097AD8(short x, short y, char *text, float xScale, float yScale);
extern void func_09A4C0(float xScale, float yScale, short left, short top, short right, short bottom,
                        unsigned int color0, unsigned int color1, unsigned int color2, unsigned int color3,
                        float zScale);
extern char *func_10F9D0(int id);
extern int sprintf(char *buffer, const char *format, ...);

#define DRAW_LABEL(row, id) \
    next = func_1198F8(row); \
    cell = next; \
    func_09A4C0(1.0f, 1.0f, panel.left, cell.top, panel.right, cell.bottom, \
                0x40401000, 0x40401000, 0x40401000, 0x40401000, 0.0f); \
    func_097AD8(cell.left, cell.bottom, func_10F9D0(id), 1.0f, 1.0f);

#define DRAW_NUMBER(column, field) \
    sprintf(text, D_001D0E88, D_002E1290[i].field); \
    next = func_1199F8(column, i); \
    cell = next; \
    func_097840(cell.left, cell.bottom, text);

void func_11BA50(void)
{
    Rect cell;
    Rect panel;
    Rect next;
    char text[32];
    unsigned int i;

    func_09C688(0x238, &panel, 0.0f);
    DRAW_LABEL(1, 0x28D)
    DRAW_LABEL(2, 0x28E)
    DRAW_LABEL(3, 0x25A)
    DRAW_LABEL(4, 0x25B)
    DRAW_LABEL(5, 0x25C)
    DRAW_LABEL(6, 0x25D)
    for (i = 0; i < 4; i++) {
        if (D_002E1290[i].name[0] != 0) {
            next = func_1199F8(0, i);
            cell = next;
            func_098710(func_0965A0(&cell), cell.bottom, D_002E1290[i].name);
            DRAW_NUMBER(1, v_2C)
            DRAW_NUMBER(2, v_30)
            DRAW_NUMBER(3, v_0C)
            DRAW_NUMBER(4, v_10)
            DRAW_NUMBER(5, v_14)
        }
    }
    next = func_1199F8(6, 0);
    cell = next;
    func_097840(cell.left, cell.bottom, D_002E1210);
}
