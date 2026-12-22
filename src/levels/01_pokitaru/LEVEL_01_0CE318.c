/* RAC5 role
 * Symbol: func_0CE318
 * Name: DrawCollectionListPage
 * Kind: descriptive
 * Subsystem: Menus / List page
 * Confidence: medium
 * Behavior: Draws a menu page with a list of 25 entries. It draws the page
 *   title, two button captions, the list itself and a count out of 25. For the
 *   selected row it builds the title text, with a number that depends on a
 *   global mode for two special titles, refreshes the text panel when the row
 *   changed, and draws the panel, the description and an optional marker.
 * Evidence: func_0AE708 returns the rectangle of a layout slot, func_1324B0
 *   looks a text up by number, func_0BA460 draws the list D_0032C7D8 and
 *   func_0BA408 returns its selected row. The sibling body at 0x0CE790 builds
 *   the same list with 25 rows. The subject of the page (possibly the skill
 *   points) is not confirmed.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0CE318; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0CE318 */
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

extern char D_00214308[];
extern char D_0032C3C0[];
extern unsigned char D_0032C7D0;
extern char D_0032C7D8[];
extern Panel D_0032C880;
extern Row *D_00202E00;

extern void func_0AEAA8(int id, unsigned int color, float f);
extern int func_0AE708(unsigned int id, Rect *out, float f);
extern int func_0A8680(Rect *r);
extern char *func_1324B0(int id);
extern void func_0AA790(short x, short y, char *text);
extern void func_0AB0F8(short x, short y, char *text, float sx, float sy);
extern void func_0A9B58(short x, short y, char *text, float sx, float sy);
extern void func_0A8CB0(unsigned char value);
extern void func_0BA460(void *list);
extern int sprintf(char *out, const char *format, ...);
extern void func_0A98C0(short x, short y, char *text);
extern Row *func_0BA408(void *list);
extern int func_028290(void);
extern void func_0AB4C8(Panel *p);
extern void func_0A8CA0(unsigned int color);
extern void func_0AB500(Panel *p);
extern void func_0AAEA0(short x, short y, char *text);
extern int func_134158(int slot, Rect *r, unsigned int color);

void func_0CE318(void)
{
    char count[16];
    Rect r;
    Row *row;

    func_0AEAA8(0x40, 0xFFFFFFFF, 0.0f);
    func_0AE708(0x26F, &r, 0.0f);
    func_0AA790(func_0A8680(&r), r.bottom, func_1324B0(0x2CE));
    func_0AE708(0x271, &r, 0.0f);
    func_0AB0F8(r.right, r.bottom, func_1324B0(0x1CA), 0.9f, 0.9f);
    func_0AE708(0x26A, &r, 0.0f);
    func_0A9B58(r.left, r.bottom, func_1324B0(0x2CA), 0.9f, 0.9f);
    func_0A8CB0(0);
    func_0BA460(D_0032C7D8);
    func_0A8CB0(1);
    func_0AE708(0x26E, &r, 0.0f);
    sprintf(count, D_00214308, D_0032C7D0, 25);
    func_0A98C0(r.left, r.bottom, count);
    row = func_0BA408(D_0032C7D8);
    if (row == 0)
        return;
    if (row->title == 0xFDF) {
        if (func_028290())
            sprintf(D_0032C3C0, func_1324B0(0xFDF), 0x3B6);
        else
            sprintf(D_0032C3C0, func_1324B0(0xFDF), 0x258);
        D_0032C880.text = D_0032C3C0;
    } else if (row->title == 0xFE5) {
        if (func_028290())
            sprintf(D_0032C3C0, func_1324B0(0xFE5), 0x79E);
        else
            sprintf(D_0032C3C0, func_1324B0(0xFE5), 0x5FF);
        D_0032C880.text = D_0032C3C0;
    } else {
        D_0032C880.text = func_1324B0(row->title);
    }
    if (D_00202E00 != row) {
        func_0AB4C8(&D_0032C880);
        D_00202E00 = row;
    }
    func_0A8CA0(0xFFFFFFFF);
    func_0AB500(&D_0032C880);
    func_0AE708(0x26C, &r, 0.0f);
    func_0AAEA0(r.right, r.bottom, func_1324B0(row->description));
    if (row->marker) {
        func_0AE708(0x270, &r, 0.0f);
        func_134158(0, &r, 0xFFFFFFFF);
    }
}
