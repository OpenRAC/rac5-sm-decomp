/* RAC5 role
 * Symbol: func_0CE100
 * Name: DrawCollectionListPage
 * Kind: descriptive
 * Subsystem: Menus / List page
 * Confidence: medium
 * Behavior: Draws a menu page with a list of 25 entries. It draws the page
 *   title, two button captions, the list itself and a count out of 25. For the
 *   selected row it builds the title text, with a number that depends on a
 *   global mode for two special titles, refreshes the text panel when the row
 *   changed, and draws the panel, the description and an optional marker.
 * Evidence: func_0AE488 returns the rectangle of a layout slot, func_130878
 *   looks a text up by number, func_0BA248 draws the list D_00347658 and
 *   func_0BA1F0 returns its selected row. The sibling body at 0x0CE790 builds
 *   the same list with 25 rows. The subject of the page (possibly the skill
 *   points) is not confirmed.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0CE100; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0CE100 */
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

extern char D_0022D208[];
extern char D_00347240[];
extern unsigned char D_00347650;
extern char D_00347658[];
extern Panel D_00347700;
extern Row *D_0021B480;

extern void func_0AE828(int id, unsigned int color, float f);
extern int func_0AE488(unsigned int id, Rect *out, float f);
extern int func_0A8400(Rect *r);
extern char *func_130878(int id);
extern void func_0AA510(short x, short y, char *text);
extern void func_0AAE78(short x, short y, char *text, float sx, float sy);
extern void func_0A98D8(short x, short y, char *text, float sx, float sy);
extern void func_0A8A30(unsigned char value);
extern void func_0BA248(void *list);
extern int sprintf(char *out, const char *format, ...);
extern void func_0A9640(short x, short y, char *text);
extern Row *func_0BA1F0(void *list);
extern int func_028170(void);
extern void func_0AB248(Panel *p);
extern void func_0A8A20(unsigned int color);
extern void func_0AB280(Panel *p);
extern void func_0AAC20(short x, short y, char *text);
extern int func_132520(int slot, Rect *r, unsigned int color);

void func_0CE100(void)
{
    char count[16];
    Rect r;
    Row *row;

    func_0AE828(0x40, 0xFFFFFFFF, 0.0f);
    func_0AE488(0x26F, &r, 0.0f);
    func_0AA510(func_0A8400(&r), r.bottom, func_130878(0x2CE));
    func_0AE488(0x271, &r, 0.0f);
    func_0AAE78(r.right, r.bottom, func_130878(0x1CA), 0.9f, 0.9f);
    func_0AE488(0x26A, &r, 0.0f);
    func_0A98D8(r.left, r.bottom, func_130878(0x2CA), 0.9f, 0.9f);
    func_0A8A30(0);
    func_0BA248(D_00347658);
    func_0A8A30(1);
    func_0AE488(0x26E, &r, 0.0f);
    sprintf(count, D_0022D208, D_00347650, 25);
    func_0A9640(r.left, r.bottom, count);
    row = func_0BA1F0(D_00347658);
    if (row == 0)
        return;
    if (row->title == 0xFDF) {
        if (func_028170())
            sprintf(D_00347240, func_130878(0xFDF), 0x3B6);
        else
            sprintf(D_00347240, func_130878(0xFDF), 0x258);
        D_00347700.text = D_00347240;
    } else if (row->title == 0xFE5) {
        if (func_028170())
            sprintf(D_00347240, func_130878(0xFE5), 0x79E);
        else
            sprintf(D_00347240, func_130878(0xFE5), 0x5FF);
        D_00347700.text = D_00347240;
    } else {
        D_00347700.text = func_130878(row->title);
    }
    if (D_0021B480 != row) {
        func_0AB248(&D_00347700);
        D_0021B480 = row;
    }
    func_0A8A20(0xFFFFFFFF);
    func_0AB280(&D_00347700);
    func_0AE488(0x26C, &r, 0.0f);
    func_0AAC20(r.right, r.bottom, func_130878(row->description));
    if (row->marker) {
        func_0AE488(0x270, &r, 0.0f);
        func_132520(0, &r, 0xFFFFFFFF);
    }
}
