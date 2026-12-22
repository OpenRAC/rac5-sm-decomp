/* RAC5 role
 * Symbol: func_0D0378
 * Name: DrawCollectionListPage
 * Kind: descriptive
 * Subsystem: Menus / List page
 * Confidence: medium
 * Behavior: Draws a menu page with a list of 25 entries. It draws the page
 *   title, two button captions, the list itself and a count out of 25. For the
 *   selected row it builds the title text, with a number that depends on a
 *   global mode for two special titles, refreshes the text panel when the row
 *   changed, and draws the panel, the description and an optional marker.
 * Evidence: func_0B0708 returns the rectangle of a layout slot, func_1354B0
 *   looks a text up by number, func_0BC4C0 draws the list D_003420D8 and
 *   func_0BC468 returns its selected row. The sibling body at 0x0CE790 builds
 *   the same list with 25 rows. The subject of the page (possibly the skill
 *   points) is not confirmed.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0D0378; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0D0378 */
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

extern char D_00229008[];
extern char D_00341CC0[];
extern unsigned char D_003420D0;
extern char D_003420D8[];
extern Panel D_00342180;
extern Row *D_00217100;

extern void func_0B0AA8(int id, unsigned int color, float f);
extern int func_0B0708(unsigned int id, Rect *out, float f);
extern int func_0AA680(Rect *r);
extern char *func_1354B0(int id);
extern void func_0AC790(short x, short y, char *text);
extern void func_0AD0F8(short x, short y, char *text, float sx, float sy);
extern void func_0ABB58(short x, short y, char *text, float sx, float sy);
extern void func_0AACB0(unsigned char value);
extern void func_0BC4C0(void *list);
extern int sprintf(char *out, const char *format, ...);
extern void func_0AB8C0(short x, short y, char *text);
extern Row *func_0BC468(void *list);
extern int func_0285F0(void);
extern void func_0AD4C8(Panel *p);
extern void func_0AACA0(unsigned int color);
extern void func_0AD500(Panel *p);
extern void func_0ACEA0(short x, short y, char *text);
extern int func_137158(int slot, Rect *r, unsigned int color);

void func_0D0378(void)
{
    char count[16];
    Rect r;
    Row *row;

    func_0B0AA8(0x40, 0xFFFFFFFF, 0.0f);
    func_0B0708(0x26F, &r, 0.0f);
    func_0AC790(func_0AA680(&r), r.bottom, func_1354B0(0x2CE));
    func_0B0708(0x271, &r, 0.0f);
    func_0AD0F8(r.right, r.bottom, func_1354B0(0x1CA), 0.9f, 0.9f);
    func_0B0708(0x26A, &r, 0.0f);
    func_0ABB58(r.left, r.bottom, func_1354B0(0x2CA), 0.9f, 0.9f);
    func_0AACB0(0);
    func_0BC4C0(D_003420D8);
    func_0AACB0(1);
    func_0B0708(0x26E, &r, 0.0f);
    sprintf(count, D_00229008, D_003420D0, 25);
    func_0AB8C0(r.left, r.bottom, count);
    row = func_0BC468(D_003420D8);
    if (row == 0)
        return;
    if (row->title == 0xFDF) {
        if (func_0285F0())
            sprintf(D_00341CC0, func_1354B0(0xFDF), 0x3B6);
        else
            sprintf(D_00341CC0, func_1354B0(0xFDF), 0x258);
        D_00342180.text = D_00341CC0;
    } else if (row->title == 0xFE5) {
        if (func_0285F0())
            sprintf(D_00341CC0, func_1354B0(0xFE5), 0x79E);
        else
            sprintf(D_00341CC0, func_1354B0(0xFE5), 0x5FF);
        D_00342180.text = D_00341CC0;
    } else {
        D_00342180.text = func_1354B0(row->title);
    }
    if (D_00217100 != row) {
        func_0AD4C8(&D_00342180);
        D_00217100 = row;
    }
    func_0AACA0(0xFFFFFFFF);
    func_0AD500(&D_00342180);
    func_0B0708(0x26C, &r, 0.0f);
    func_0ACEA0(r.right, r.bottom, func_1354B0(row->description));
    if (row->marker) {
        func_0B0708(0x270, &r, 0.0f);
        func_137158(0, &r, 0xFFFFFFFF);
    }
}
