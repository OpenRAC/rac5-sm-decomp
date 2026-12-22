/* RAC5 role
 * Symbol: func_0D92C0
 * Name: DrawCollectionListPage
 * Kind: descriptive
 * Subsystem: Menus / List page
 * Confidence: medium
 * Behavior: Draws a menu page with a list of 25 entries. It draws the page
 *   title, two button captions, the list itself and a count out of 25. For the
 *   selected row it builds the title text, with a number that depends on a
 *   global mode for two special titles, refreshes the text panel when the row
 *   changed, and draws the panel, the description and an optional marker.
 * Evidence: func_0B9040 returns the rectangle of a layout slot, func_1439E8
 *   looks a text up by number, func_0C5350 draws the list D_0037BA58 and
 *   func_0C52F8 returns its selected row. The sibling body at 0x0CE790 builds
 *   the same list with 25 rows. The subject of the page (possibly the skill
 *   points) is not confirmed.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0D92C0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0D92C0 */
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

extern char D_0025DF88[];
extern char D_0037B640[];
extern unsigned char D_0037BA50;
extern char D_0037BA58[];
extern Panel D_0037BB00;
extern Row *D_0024BCC0;

extern void func_0B93E0(int id, unsigned int color, float f);
extern int func_0B9040(unsigned int id, Rect *out, float f);
extern int func_0B2F78(Rect *r);
extern char *func_1439E8(int id);
extern void func_0B50C8(short x, short y, char *text);
extern void func_0B5A30(short x, short y, char *text, float sx, float sy);
extern void func_0B4490(short x, short y, char *text, float sx, float sy);
extern void func_0B35E8(unsigned char value);
extern void func_0C5350(void *list);
extern int sprintf(char *out, const char *format, ...);
extern void func_0B41F8(short x, short y, char *text);
extern Row *func_0C52F8(void *list);
extern int func_0288B8(void);
extern void func_0B5E00(Panel *p);
extern void func_0B35D8(unsigned int color);
extern void func_0B5E38(Panel *p);
extern void func_0B57D8(short x, short y, char *text);
extern int func_145690(int slot, Rect *r, unsigned int color);

void func_0D92C0(void)
{
    char count[16];
    Rect r;
    Row *row;

    func_0B93E0(0x40, 0xFFFFFFFF, 0.0f);
    func_0B9040(0x26F, &r, 0.0f);
    func_0B50C8(func_0B2F78(&r), r.bottom, func_1439E8(0x2CE));
    func_0B9040(0x271, &r, 0.0f);
    func_0B5A30(r.right, r.bottom, func_1439E8(0x1CA), 0.9f, 0.9f);
    func_0B9040(0x26A, &r, 0.0f);
    func_0B4490(r.left, r.bottom, func_1439E8(0x2CA), 0.9f, 0.9f);
    func_0B35E8(0);
    func_0C5350(D_0037BA58);
    func_0B35E8(1);
    func_0B9040(0x26E, &r, 0.0f);
    sprintf(count, D_0025DF88, D_0037BA50, 25);
    func_0B41F8(r.left, r.bottom, count);
    row = func_0C52F8(D_0037BA58);
    if (row == 0)
        return;
    if (row->title == 0xFDF) {
        if (func_0288B8())
            sprintf(D_0037B640, func_1439E8(0xFDF), 0x3B6);
        else
            sprintf(D_0037B640, func_1439E8(0xFDF), 0x258);
        D_0037BB00.text = D_0037B640;
    } else if (row->title == 0xFE5) {
        if (func_0288B8())
            sprintf(D_0037B640, func_1439E8(0xFE5), 0x79E);
        else
            sprintf(D_0037B640, func_1439E8(0xFE5), 0x5FF);
        D_0037BB00.text = D_0037B640;
    } else {
        D_0037BB00.text = func_1439E8(row->title);
    }
    if (D_0024BCC0 != row) {
        func_0B5E00(&D_0037BB00);
        D_0024BCC0 = row;
    }
    func_0B35D8(0xFFFFFFFF);
    func_0B5E38(&D_0037BB00);
    func_0B9040(0x26C, &r, 0.0f);
    func_0B57D8(r.right, r.bottom, func_1439E8(row->description));
    if (row->marker) {
        func_0B9040(0x270, &r, 0.0f);
        func_145690(0, &r, 0xFFFFFFFF);
    }
}
