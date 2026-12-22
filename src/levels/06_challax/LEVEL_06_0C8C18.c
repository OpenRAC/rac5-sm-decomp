/* RAC5 role
 * Symbol: func_0C8C18
 * Name: DrawCollectionListPage
 * Kind: descriptive
 * Subsystem: Menus / List page
 * Confidence: medium
 * Behavior: Draws a menu page with a list of 25 entries. It draws the page
 *   title, two button captions, the list itself and a count out of 25. For the
 *   selected row it builds the title text, with a number that depends on a
 *   global mode for two special titles, refreshes the text panel when the row
 *   changed, and draws the panel, the description and an optional marker.
 * Evidence: func_0A8ED8 returns the rectangle of a layout slot, func_128B80
 *   looks a text up by number, func_0B4D60 draws the list D_00319558 and
 *   func_0B4D08 returns its selected row. The sibling body at 0x0CE790 builds
 *   the same list with 25 rows. The subject of the page (possibly the skill
 *   points) is not confirmed.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0C8C18; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0C8C18 */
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

extern char D_00203188[];
extern char D_00319140[];
extern unsigned char D_00319550;
extern char D_00319558[];
extern Panel D_00319600;
extern Row *D_001F1D00;

extern void func_0A9278(int id, unsigned int color, float f);
extern int func_0A8ED8(unsigned int id, Rect *out, float f);
extern int func_0A2E50(Rect *r);
extern char *func_128B80(int id);
extern void func_0A4F60(short x, short y, char *text);
extern void func_0A58C8(short x, short y, char *text, float sx, float sy);
extern void func_0A4328(short x, short y, char *text, float sx, float sy);
extern void func_0A3480(unsigned char value);
extern void func_0B4D60(void *list);
extern int sprintf(char *out, const char *format, ...);
extern void func_0A4090(short x, short y, char *text);
extern Row *func_0B4D08(void *list);
extern int func_026840(void);
extern void func_0A5C98(Panel *p);
extern void func_0A3470(unsigned int color);
extern void func_0A5CD0(Panel *p);
extern void func_0A5670(short x, short y, char *text);
extern int func_12A828(int slot, Rect *r, unsigned int color);

void func_0C8C18(void)
{
    char count[16];
    Rect r;
    Row *row;

    func_0A9278(0x40, 0xFFFFFFFF, 0.0f);
    func_0A8ED8(0x26F, &r, 0.0f);
    func_0A4F60(func_0A2E50(&r), r.bottom, func_128B80(0x2CE));
    func_0A8ED8(0x271, &r, 0.0f);
    func_0A58C8(r.right, r.bottom, func_128B80(0x1CA), 0.9f, 0.9f);
    func_0A8ED8(0x26A, &r, 0.0f);
    func_0A4328(r.left, r.bottom, func_128B80(0x2CA), 0.9f, 0.9f);
    func_0A3480(0);
    func_0B4D60(D_00319558);
    func_0A3480(1);
    func_0A8ED8(0x26E, &r, 0.0f);
    sprintf(count, D_00203188, D_00319550, 25);
    func_0A4090(r.left, r.bottom, count);
    row = func_0B4D08(D_00319558);
    if (row == 0)
        return;
    if (row->title == 0xFDF) {
        if (func_026840())
            sprintf(D_00319140, func_128B80(0xFDF), 0x3B6);
        else
            sprintf(D_00319140, func_128B80(0xFDF), 0x258);
        D_00319600.text = D_00319140;
    } else if (row->title == 0xFE5) {
        if (func_026840())
            sprintf(D_00319140, func_128B80(0xFE5), 0x79E);
        else
            sprintf(D_00319140, func_128B80(0xFE5), 0x5FF);
        D_00319600.text = D_00319140;
    } else {
        D_00319600.text = func_128B80(row->title);
    }
    if (D_001F1D00 != row) {
        func_0A5C98(&D_00319600);
        D_001F1D00 = row;
    }
    func_0A3470(0xFFFFFFFF);
    func_0A5CD0(&D_00319600);
    func_0A8ED8(0x26C, &r, 0.0f);
    func_0A5670(r.right, r.bottom, func_128B80(row->description));
    if (row->marker) {
        func_0A8ED8(0x270, &r, 0.0f);
        func_12A828(0, &r, 0xFFFFFFFF);
    }
}
