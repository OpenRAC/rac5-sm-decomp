/* RAC5 role
 * Symbol: func_0D3BB0
 * Name: DrawCollectionListPage
 * Kind: descriptive
 * Subsystem: Menus / List page
 * Confidence: medium
 * Behavior: Draws a menu page with a list of 25 entries. It draws the page
 *   title, two button captions, the list itself and a count out of 25. For the
 *   selected row it builds the title text, with a number that depends on a
 *   global mode for two special titles, refreshes the text panel when the row
 *   changed, and draws the panel, the description and an optional marker.
 * Evidence: func_0B3958 returns the rectangle of a layout slot, func_13E930
 *   looks a text up by number, func_0BFC40 draws the list D_00346FD8 and
 *   func_0BFBE8 returns its selected row. The sibling body at 0x0CE790 builds
 *   the same list with 25 rows. The subject of the page (possibly the skill
 *   points) is not confirmed.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0D3BB0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0D3BB0 */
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

extern char D_0022DC88[];
extern char D_00346BC0[];
extern unsigned char D_00346FD0;
extern char D_00346FD8[];
extern Panel D_00347080;
extern Row *D_0021C2C0;

extern void func_0B3CF8(int id, unsigned int color, float f);
extern int func_0B3958(unsigned int id, Rect *out, float f);
extern int func_0AD890(Rect *r);
extern char *func_13E930(int id);
extern void func_0AF9E0(short x, short y, char *text);
extern void func_0B0348(short x, short y, char *text, float sx, float sy);
extern void func_0AEDA8(short x, short y, char *text, float sx, float sy);
extern void func_0ADF00(unsigned char value);
extern void func_0BFC40(void *list);
extern int sprintf(char *out, const char *format, ...);
extern void func_0AEB10(short x, short y, char *text);
extern Row *func_0BFBE8(void *list);
extern int func_027EF8(void);
extern void func_0B0718(Panel *p);
extern void func_0ADEF0(unsigned int color);
extern void func_0B0750(Panel *p);
extern void func_0B00F0(short x, short y, char *text);
extern int func_1405D8(int slot, Rect *r, unsigned int color);

void func_0D3BB0(void)
{
    char count[16];
    Rect r;
    Row *row;

    func_0B3CF8(0x40, 0xFFFFFFFF, 0.0f);
    func_0B3958(0x26F, &r, 0.0f);
    func_0AF9E0(func_0AD890(&r), r.bottom, func_13E930(0x2CE));
    func_0B3958(0x271, &r, 0.0f);
    func_0B0348(r.right, r.bottom, func_13E930(0x1CA), 0.9f, 0.9f);
    func_0B3958(0x26A, &r, 0.0f);
    func_0AEDA8(r.left, r.bottom, func_13E930(0x2CA), 0.9f, 0.9f);
    func_0ADF00(0);
    func_0BFC40(D_00346FD8);
    func_0ADF00(1);
    func_0B3958(0x26E, &r, 0.0f);
    sprintf(count, D_0022DC88, D_00346FD0, 25);
    func_0AEB10(r.left, r.bottom, count);
    row = func_0BFBE8(D_00346FD8);
    if (row == 0)
        return;
    if (row->title == 0xFDF) {
        if (func_027EF8())
            sprintf(D_00346BC0, func_13E930(0xFDF), 0x3B6);
        else
            sprintf(D_00346BC0, func_13E930(0xFDF), 0x258);
        D_00347080.text = D_00346BC0;
    } else if (row->title == 0xFE5) {
        if (func_027EF8())
            sprintf(D_00346BC0, func_13E930(0xFE5), 0x79E);
        else
            sprintf(D_00346BC0, func_13E930(0xFE5), 0x5FF);
        D_00347080.text = D_00346BC0;
    } else {
        D_00347080.text = func_13E930(row->title);
    }
    if (D_0021C2C0 != row) {
        func_0B0718(&D_00347080);
        D_0021C2C0 = row;
    }
    func_0ADEF0(0xFFFFFFFF);
    func_0B0750(&D_00347080);
    func_0B3958(0x26C, &r, 0.0f);
    func_0B00F0(r.right, r.bottom, func_13E930(row->description));
    if (row->marker) {
        func_0B3958(0x270, &r, 0.0f);
        func_1405D8(0, &r, 0xFFFFFFFF);
    }
}
