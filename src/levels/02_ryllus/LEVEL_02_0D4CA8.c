/* RAC5 role
 * Symbol: func_0D4CA8
 * Name: DrawCollectionListPage
 * Kind: descriptive
 * Subsystem: Menus / List page
 * Confidence: medium
 * Behavior: Draws a menu page with a list of 25 entries. It draws the page
 *   title, two button captions, the list itself and a count out of 25. For the
 *   selected row it builds the title text, with a number that depends on a
 *   global mode for two special titles, refreshes the text panel when the row
 *   changed, and draws the panel, the description and an optional marker.
 * Evidence: func_0B5018 returns the rectangle of a layout slot, func_138860
 *   looks a text up by number, func_0C0D70 draws the list D_00343CD8 and
 *   func_0C0D18 returns its selected row. The sibling body at 0x0CE790 builds
 *   the same list with 25 rows. The subject of the page (possibly the skill
 *   points) is not confirmed.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0D4CA8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0D4CA8 */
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

extern char D_00229288[];
extern char D_003438C0[];
extern unsigned char D_00343CD0;
extern char D_00343CD8[];
extern Panel D_00343D80;
extern Row *D_00217DC0;

extern void func_0B53B8(int id, unsigned int color, float f);
extern int func_0B5018(unsigned int id, Rect *out, float f);
extern int func_0AEF90(Rect *r);
extern char *func_138860(int id);
extern void func_0B10A0(short x, short y, char *text);
extern void func_0B1A08(short x, short y, char *text, float sx, float sy);
extern void func_0B0468(short x, short y, char *text, float sx, float sy);
extern void func_0AF5C0(unsigned char value);
extern void func_0C0D70(void *list);
extern int sprintf(char *out, const char *format, ...);
extern void func_0B01D0(short x, short y, char *text);
extern Row *func_0C0D18(void *list);
extern int func_028A78(void);
extern void func_0B1DD8(Panel *p);
extern void func_0AF5B0(unsigned int color);
extern void func_0B1E10(Panel *p);
extern void func_0B17B0(short x, short y, char *text);
extern int func_13A508(int slot, Rect *r, unsigned int color);

void func_0D4CA8(void)
{
    char count[16];
    Rect r;
    Row *row;

    func_0B53B8(0x40, 0xFFFFFFFF, 0.0f);
    func_0B5018(0x26F, &r, 0.0f);
    func_0B10A0(func_0AEF90(&r), r.bottom, func_138860(0x2CE));
    func_0B5018(0x271, &r, 0.0f);
    func_0B1A08(r.right, r.bottom, func_138860(0x1CA), 0.9f, 0.9f);
    func_0B5018(0x26A, &r, 0.0f);
    func_0B0468(r.left, r.bottom, func_138860(0x2CA), 0.9f, 0.9f);
    func_0AF5C0(0);
    func_0C0D70(D_00343CD8);
    func_0AF5C0(1);
    func_0B5018(0x26E, &r, 0.0f);
    sprintf(count, D_00229288, D_00343CD0, 25);
    func_0B01D0(r.left, r.bottom, count);
    row = func_0C0D18(D_00343CD8);
    if (row == 0)
        return;
    if (row->title == 0xFDF) {
        if (func_028A78())
            sprintf(D_003438C0, func_138860(0xFDF), 0x3B6);
        else
            sprintf(D_003438C0, func_138860(0xFDF), 0x258);
        D_00343D80.text = D_003438C0;
    } else if (row->title == 0xFE5) {
        if (func_028A78())
            sprintf(D_003438C0, func_138860(0xFE5), 0x79E);
        else
            sprintf(D_003438C0, func_138860(0xFE5), 0x5FF);
        D_00343D80.text = D_003438C0;
    } else {
        D_00343D80.text = func_138860(row->title);
    }
    if (D_00217DC0 != row) {
        func_0B1DD8(&D_00343D80);
        D_00217DC0 = row;
    }
    func_0AF5B0(0xFFFFFFFF);
    func_0B1E10(&D_00343D80);
    func_0B5018(0x26C, &r, 0.0f);
    func_0B17B0(r.right, r.bottom, func_138860(row->description));
    if (row->marker) {
        func_0B5018(0x270, &r, 0.0f);
        func_13A508(0, &r, 0xFFFFFFFF);
    }
}
