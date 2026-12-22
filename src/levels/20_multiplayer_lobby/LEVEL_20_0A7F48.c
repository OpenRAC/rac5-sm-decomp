/* RAC5 role
 * Symbol: func_0A7F48
 * Name: DrawCollectionListPage
 * Kind: descriptive
 * Subsystem: Menus / List page
 * Confidence: medium
 * Behavior: Draws a menu page with a list of 25 entries. It draws the page
 *   title, two button captions, the list itself and a count out of 25. For the
 *   selected row it builds the title text, with a number that depends on a
 *   global mode for two special titles, refreshes the text panel when the row
 *   changed, and draws the panel, the description and an optional marker.
 * Evidence: func_0874F0 returns the rectangle of a layout slot, func_0E2118
 *   looks a text up by number, func_0939E0 draws the list D_0019E098 and
 *   func_093988 returns its selected row. The sibling body at 0x0CE790 builds
 *   the same list with 25 rows. The subject of the page (possibly the skill
 *   points) is not confirmed.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0A7F48; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0A7F48 */
typedef struct Rect {
    short left;
    char pad02[6];
    short right;
    char pad0a[2];
    short bottom;
    char pad0e[2];
} Rect;

typedef struct Row {
    char pad00[0xD4];
    int title;
    int description;
    int marker;
} Row;

typedef struct Panel {
    char pad00[0x14];
    char *text;
} Panel;

extern char D_0012A248[];
extern char D_0019DC80[];
extern unsigned char D_0019E090;
extern char D_0019E098[];
extern Panel D_0019E140;
extern Row *D_00113390;

extern void func_087890(int id, unsigned int color, float f);
extern int func_0874F0(unsigned int id, Rect *out, float f);
extern int func_081408(Rect *r);
extern char *func_0E2118(int id);
extern void func_083578(short x, short y, char *text);
extern void func_083EE0(short x, short y, char *text, float sx, float sy);
extern void func_082940(short x, short y, char *text, float sx, float sy);
extern void func_081A68(unsigned char value);
extern void func_0939E0(void *list);
extern int sprintf(char *out, const char *format, ...);
extern void func_0826A8(short x, short y, char *text);
extern Row *func_093988(void *list);
extern int func_022980(void);
extern void func_0842B0(Panel *p);
extern void func_081A58(unsigned int color);
extern void func_0842E8(Panel *p);
extern void func_083C88(short x, short y, char *text);
extern int func_0E3CB0(int slot, Rect *r, unsigned int color);

void func_0A7F48(void)
{
    char count[16];
    Rect r;
    Row *row;

    func_087890(0x40, 0xFFFFFFFF, 0.0f);
    func_0874F0(0x26F, &r, 0.0f);
    func_083578(func_081408(&r), r.bottom, func_0E2118(0x2CE));
    func_0874F0(0x271, &r, 0.0f);
    func_083EE0(r.right, r.bottom, func_0E2118(0x1CA), 0.9f, 0.9f);
    func_0874F0(0x26A, &r, 0.0f);
    func_082940(r.left, r.bottom, func_0E2118(0x2CA), 0.9f, 0.9f);
    func_081A68(0);
    func_0939E0(D_0019E098);
    func_081A68(1);
    func_0874F0(0x26E, &r, 0.0f);
    sprintf(count, D_0012A248, D_0019E090, 25);
    func_0826A8(r.left, r.bottom, count);
    row = func_093988(D_0019E098);
    if (row == 0)
        return;
    if (row->title == 0xFDF) {
        if (func_022980())
            sprintf(D_0019DC80, func_0E2118(0xFDF), 0x3B6);
        else
            sprintf(D_0019DC80, func_0E2118(0xFDF), 0x258);
        D_0019E140.text = D_0019DC80;
    } else if (row->title == 0xFE5) {
        if (func_022980())
            sprintf(D_0019DC80, func_0E2118(0xFE5), 0x79E);
        else
            sprintf(D_0019DC80, func_0E2118(0xFE5), 0x5FF);
        D_0019E140.text = D_0019DC80;
    } else {
        D_0019E140.text = func_0E2118(row->title);
    }
    if (D_00113390 != row) {
        func_0842B0(&D_0019E140);
        D_00113390 = row;
    }
    func_081A58(0xFFFFFFFF);
    func_0842E8(&D_0019E140);
    func_0874F0(0x26C, &r, 0.0f);
    func_083C88(r.right, r.bottom, func_0E2118(row->description));
    if (row->marker) {
        func_0874F0(0x270, &r, 0.0f);
        func_0E3CB0(0, &r, 0xFFFFFFFF);
    }
}
