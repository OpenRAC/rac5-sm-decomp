/* RAC5 role
 * Symbol: func_0CC8C0
 * Name: DrawCollectionListPage
 * Kind: descriptive
 * Subsystem: Menus / List page
 * Confidence: medium
 * Behavior: Draws a menu page with a list of 25 entries. It draws the page
 *   title, two button captions, the list itself and a count out of 25. For the
 *   selected row it builds the title text, with a number that depends on a
 *   global mode for two special titles, refreshes the text panel when the row
 *   changed, and draws the panel, the description and an optional marker.
 * Evidence: func_0ACCC8 returns the rectangle of a layout slot, func_12DE28
 *   looks a text up by number, func_0B8A08 draws the list D_00318698 and
 *   func_0B89B0 returns its selected row. The sibling body at 0x0CE790 builds
 *   the same list with 25 rows. The subject of the page (possibly the skill
 *   points) is not confirmed.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0CC8C0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0CC8C0 */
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

extern char D_00203208[];
extern char D_00318280[];
extern unsigned char D_00318690;
extern char D_00318698[];
extern Panel D_00318740;
extern Row *D_001F2180;

extern void func_0AD068(int id, unsigned int color, float f);
extern int func_0ACCC8(unsigned int id, Rect *out, float f);
extern int func_0A6C40(Rect *r);
extern char *func_12DE28(int id);
extern void func_0A8D50(short x, short y, char *text);
extern void func_0A96B8(short x, short y, char *text, float sx, float sy);
extern void func_0A8118(short x, short y, char *text, float sx, float sy);
extern void func_0A7270(unsigned char value);
extern void func_0B8A08(void *list);
extern int sprintf(char *out, const char *format, ...);
extern void func_0A7E80(short x, short y, char *text);
extern Row *func_0B89B0(void *list);
extern int func_0270A8(void);
extern void func_0A9A88(Panel *p);
extern void func_0A7260(unsigned int color);
extern void func_0A9AC0(Panel *p);
extern void func_0A9460(short x, short y, char *text);
extern int func_12FAD0(int slot, Rect *r, unsigned int color);

void func_0CC8C0(void)
{
    char count[16];
    Rect r;
    Row *row;

    func_0AD068(0x40, 0xFFFFFFFF, 0.0f);
    func_0ACCC8(0x26F, &r, 0.0f);
    func_0A8D50(func_0A6C40(&r), r.bottom, func_12DE28(0x2CE));
    func_0ACCC8(0x271, &r, 0.0f);
    func_0A96B8(r.right, r.bottom, func_12DE28(0x1CA), 0.9f, 0.9f);
    func_0ACCC8(0x26A, &r, 0.0f);
    func_0A8118(r.left, r.bottom, func_12DE28(0x2CA), 0.9f, 0.9f);
    func_0A7270(0);
    func_0B8A08(D_00318698);
    func_0A7270(1);
    func_0ACCC8(0x26E, &r, 0.0f);
    sprintf(count, D_00203208, D_00318690, 25);
    func_0A7E80(r.left, r.bottom, count);
    row = func_0B89B0(D_00318698);
    if (row == 0)
        return;
    if (row->title == 0xFDF) {
        if (func_0270A8())
            sprintf(D_00318280, func_12DE28(0xFDF), 0x3B6);
        else
            sprintf(D_00318280, func_12DE28(0xFDF), 0x258);
        D_00318740.text = D_00318280;
    } else if (row->title == 0xFE5) {
        if (func_0270A8())
            sprintf(D_00318280, func_12DE28(0xFE5), 0x79E);
        else
            sprintf(D_00318280, func_12DE28(0xFE5), 0x5FF);
        D_00318740.text = D_00318280;
    } else {
        D_00318740.text = func_12DE28(row->title);
    }
    if (D_001F2180 != row) {
        func_0A9A88(&D_00318740);
        D_001F2180 = row;
    }
    func_0A7260(0xFFFFFFFF);
    func_0A9AC0(&D_00318740);
    func_0ACCC8(0x26C, &r, 0.0f);
    func_0A9460(r.right, r.bottom, func_12DE28(row->description));
    if (row->marker) {
        func_0ACCC8(0x270, &r, 0.0f);
        func_12FAD0(0, &r, 0xFFFFFFFF);
    }
}
