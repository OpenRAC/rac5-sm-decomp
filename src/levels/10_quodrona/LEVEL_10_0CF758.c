/* RAC5 role
 * Symbol: func_0CF758
 * Name: DrawCollectionListPage
 * Kind: descriptive
 * Subsystem: Menus / List page
 * Confidence: medium
 * Behavior: Draws a menu page with a list of 25 entries. It draws the page
 *   title, two button captions, the list itself and a count out of 25. For the
 *   selected row it builds the title text, with a number that depends on a
 *   global mode for two special titles, refreshes the text panel when the row
 *   changed, and draws the panel, the description and an optional marker.
 * Evidence: func_0AF820 returns the rectangle of a layout slot, func_130310
 *   looks a text up by number, func_0BB7A8 draws the list D_00335BD8 and
 *   func_0BB750 returns its selected row. The sibling body at 0x0CE790 builds
 *   the same list with 25 rows. The subject of the page (possibly the skill
 *   points) is not confirmed.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0CF758; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0CF758 */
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

extern char D_0021D288[];
extern char D_003357C0[];
extern unsigned char D_00335BD0;
extern char D_00335BD8[];
extern Panel D_00335C80;
extern Row *D_0020BE00;

extern void func_0AFBC0(int id, unsigned int color, float f);
extern int func_0AF820(unsigned int id, Rect *out, float f);
extern int func_0A9798(Rect *r);
extern char *func_130310(int id);
extern void func_0AB8A8(short x, short y, char *text);
extern void func_0AC210(short x, short y, char *text, float sx, float sy);
extern void func_0AAC70(short x, short y, char *text, float sx, float sy);
extern void func_0A9DC8(unsigned char value);
extern void func_0BB7A8(void *list);
extern int sprintf(char *out, const char *format, ...);
extern void func_0AA9D8(short x, short y, char *text);
extern Row *func_0BB750(void *list);
extern int func_027B98(void);
extern void func_0AC5E0(Panel *p);
extern void func_0A9DB8(unsigned int color);
extern void func_0AC618(Panel *p);
extern void func_0ABFB8(short x, short y, char *text);
extern int func_131FD8(int slot, Rect *r, unsigned int color);

void func_0CF758(void)
{
    char count[16];
    Rect r;
    Row *row;

    func_0AFBC0(0x40, 0xFFFFFFFF, 0.0f);
    func_0AF820(0x26F, &r, 0.0f);
    func_0AB8A8(func_0A9798(&r), r.bottom, func_130310(0x2CE));
    func_0AF820(0x271, &r, 0.0f);
    func_0AC210(r.right, r.bottom, func_130310(0x1CA), 0.9f, 0.9f);
    func_0AF820(0x26A, &r, 0.0f);
    func_0AAC70(r.left, r.bottom, func_130310(0x2CA), 0.9f, 0.9f);
    func_0A9DC8(0);
    func_0BB7A8(D_00335BD8);
    func_0A9DC8(1);
    func_0AF820(0x26E, &r, 0.0f);
    sprintf(count, D_0021D288, D_00335BD0, 25);
    func_0AA9D8(r.left, r.bottom, count);
    row = func_0BB750(D_00335BD8);
    if (row == 0)
        return;
    if (row->title == 0xFDF) {
        if (func_027B98())
            sprintf(D_003357C0, func_130310(0xFDF), 0x3B6);
        else
            sprintf(D_003357C0, func_130310(0xFDF), 0x258);
        D_00335C80.text = D_003357C0;
    } else if (row->title == 0xFE5) {
        if (func_027B98())
            sprintf(D_003357C0, func_130310(0xFE5), 0x79E);
        else
            sprintf(D_003357C0, func_130310(0xFE5), 0x5FF);
        D_00335C80.text = D_003357C0;
    } else {
        D_00335C80.text = func_130310(row->title);
    }
    if (D_0020BE00 != row) {
        func_0AC5E0(&D_00335C80);
        D_0020BE00 = row;
    }
    func_0A9DB8(0xFFFFFFFF);
    func_0AC618(&D_00335C80);
    func_0AF820(0x26C, &r, 0.0f);
    func_0ABFB8(r.right, r.bottom, func_130310(row->description));
    if (row->marker) {
        func_0AF820(0x270, &r, 0.0f);
        func_131FD8(0, &r, 0xFFFFFFFF);
    }
}
