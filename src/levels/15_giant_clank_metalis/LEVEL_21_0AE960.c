/* RAC5 role
 * Symbol: func_0AE960
 * Name: DrawCollectionListPage
 * Kind: descriptive
 * Subsystem: Menus / List page
 * Confidence: medium
 * Behavior: Draws a menu page with a list of 25 entries. It draws the page
 *   title, two button captions, the list itself and a count out of 25. For the
 *   selected row it builds the title text, with a number that depends on a
 *   global mode for two special titles, refreshes the text panel when the row
 *   changed, and draws the panel, the description and an optional marker.
 * Evidence: func_08EFD0 returns the rectangle of a layout slot, func_0F1378
 *   looks a text up by number, func_09AAA8 draws the list D_00244018 and
 *   func_09AA50 returns its selected row. The sibling body at 0x0CE790 builds
 *   the same list with 25 rows. The subject of the page (possibly the skill
 *   points) is not confirmed.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x0AE960; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x0AE960 */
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

extern char D_00168A88[];
extern char D_00243C00[];
extern unsigned char D_00244010;
extern char D_00244018[];
extern Panel D_002440C0;
extern Row *D_00157A80;

extern void func_08F370(int id, unsigned int color, float f);
extern int func_08EFD0(unsigned int id, Rect *out, float f);
extern int func_088F48(Rect *r);
extern char *func_0F1378(int id);
extern void func_08B058(short x, short y, char *text);
extern void func_08B9C0(short x, short y, char *text, float sx, float sy);
extern void func_08A420(short x, short y, char *text, float sx, float sy);
extern void func_089578(unsigned char value);
extern void func_09AAA8(void *list);
extern int sprintf(char *out, const char *format, ...);
extern void func_08A188(short x, short y, char *text);
extern Row *func_09AA50(void *list);
extern int func_022148(void);
extern void func_08BD90(Panel *p);
extern void func_089568(unsigned int color);
extern void func_08BDC8(Panel *p);
extern void func_08B768(short x, short y, char *text);
extern int func_0F3020(int slot, Rect *r, unsigned int color);

void func_0AE960(void)
{
    char count[16];
    Rect r;
    Row *row;

    func_08F370(0x40, 0xFFFFFFFF, 0.0f);
    func_08EFD0(0x26F, &r, 0.0f);
    func_08B058(func_088F48(&r), r.bottom, func_0F1378(0x2CE));
    func_08EFD0(0x271, &r, 0.0f);
    func_08B9C0(r.right, r.bottom, func_0F1378(0x1CA), 0.9f, 0.9f);
    func_08EFD0(0x26A, &r, 0.0f);
    func_08A420(r.left, r.bottom, func_0F1378(0x2CA), 0.9f, 0.9f);
    func_089578(0);
    func_09AAA8(D_00244018);
    func_089578(1);
    func_08EFD0(0x26E, &r, 0.0f);
    sprintf(count, D_00168A88, D_00244010, 25);
    func_08A188(r.left, r.bottom, count);
    row = func_09AA50(D_00244018);
    if (row == 0)
        return;
    if (row->title == 0xFDF) {
        if (func_022148())
            sprintf(D_00243C00, func_0F1378(0xFDF), 0x3B6);
        else
            sprintf(D_00243C00, func_0F1378(0xFDF), 0x258);
        D_002440C0.text = D_00243C00;
    } else if (row->title == 0xFE5) {
        if (func_022148())
            sprintf(D_00243C00, func_0F1378(0xFE5), 0x79E);
        else
            sprintf(D_00243C00, func_0F1378(0xFE5), 0x5FF);
        D_002440C0.text = D_00243C00;
    } else {
        D_002440C0.text = func_0F1378(row->title);
    }
    if (D_00157A80 != row) {
        func_08BD90(&D_002440C0);
        D_00157A80 = row;
    }
    func_089568(0xFFFFFFFF);
    func_08BDC8(&D_002440C0);
    func_08EFD0(0x26C, &r, 0.0f);
    func_08B768(r.right, r.bottom, func_0F1378(row->description));
    if (row->marker) {
        func_08EFD0(0x270, &r, 0.0f);
        func_0F3020(0, &r, 0xFFFFFFFF);
    }
}
