/* RAC5 role
 * Symbol: func_0BC860
 * Name: DrawCollectionListPage
 * Kind: descriptive
 * Subsystem: Menus / List page
 * Confidence: medium
 * Behavior: Draws a menu page with a list of 25 entries. It draws the page
 *   title, two button captions, the list itself and a count out of 25. For the
 *   selected row it builds the title text, with a number that depends on a
 *   global mode for two special titles, refreshes the text panel when the row
 *   changed, and draws the panel, the description and an optional marker.
 * Evidence: func_09CD18 returns the rectangle of a layout slot, func_109980
 *   looks a text up by number, func_0A8908 draws the list D_00282398 and
 *   func_0A88B0 returns its selected row. The sibling body at 0x0CE790 builds
 *   the same list with 25 rows. The subject of the page (possibly the skill
 *   points) is not confirmed.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0BC860; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0BC860 */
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

extern char D_00171788[];
extern char D_00281F80[];
extern unsigned char D_00282390;
extern char D_00282398[];
extern Panel D_00282440;
extern Row *D_00162180;

extern void func_09D0B8(int id, unsigned int color, float f);
extern int func_09CD18(unsigned int id, Rect *out, float f);
extern int func_096C90(Rect *r);
extern char *func_109980(int id);
extern void func_098DA0(short x, short y, char *text);
extern void func_099708(short x, short y, char *text, float sx, float sy);
extern void func_098168(short x, short y, char *text, float sx, float sy);
extern void func_0972C0(unsigned char value);
extern void func_0A8908(void *list);
extern int sprintf(char *out, const char *format, ...);
extern void func_097ED0(short x, short y, char *text);
extern Row *func_0A88B0(void *list);
extern int func_022B28(void);
extern void func_099AD8(Panel *p);
extern void func_0972B0(unsigned int color);
extern void func_099B10(Panel *p);
extern void func_0994B0(short x, short y, char *text);
extern int func_10B628(int slot, Rect *r, unsigned int color);

void func_0BC860(void)
{
    char count[16];
    Rect r;
    Row *row;

    func_09D0B8(0x40, 0xFFFFFFFF, 0.0f);
    func_09CD18(0x26F, &r, 0.0f);
    func_098DA0(func_096C90(&r), r.bottom, func_109980(0x2CE));
    func_09CD18(0x271, &r, 0.0f);
    func_099708(r.right, r.bottom, func_109980(0x1CA), 0.9f, 0.9f);
    func_09CD18(0x26A, &r, 0.0f);
    func_098168(r.left, r.bottom, func_109980(0x2CA), 0.9f, 0.9f);
    func_0972C0(0);
    func_0A8908(D_00282398);
    func_0972C0(1);
    func_09CD18(0x26E, &r, 0.0f);
    sprintf(count, D_00171788, D_00282390, 25);
    func_097ED0(r.left, r.bottom, count);
    row = func_0A88B0(D_00282398);
    if (row == 0)
        return;
    if (row->title == 0xFDF) {
        if (func_022B28())
            sprintf(D_00281F80, func_109980(0xFDF), 0x3B6);
        else
            sprintf(D_00281F80, func_109980(0xFDF), 0x258);
        D_00282440.text = D_00281F80;
    } else if (row->title == 0xFE5) {
        if (func_022B28())
            sprintf(D_00281F80, func_109980(0xFE5), 0x79E);
        else
            sprintf(D_00281F80, func_109980(0xFE5), 0x5FF);
        D_00282440.text = D_00281F80;
    } else {
        D_00282440.text = func_109980(row->title);
    }
    if (D_00162180 != row) {
        func_099AD8(&D_00282440);
        D_00162180 = row;
    }
    func_0972B0(0xFFFFFFFF);
    func_099B10(&D_00282440);
    func_09CD18(0x26C, &r, 0.0f);
    func_0994B0(r.right, r.bottom, func_109980(row->description));
    if (row->marker) {
        func_09CD18(0x270, &r, 0.0f);
        func_10B628(0, &r, 0xFFFFFFFF);
    }
}
