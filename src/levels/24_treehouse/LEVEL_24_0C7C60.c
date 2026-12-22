/* RAC5 role
 * Symbol: func_0C7C60
 * Name: DrawCollectionListPage
 * Kind: descriptive
 * Subsystem: Menus / List page
 * Confidence: medium
 * Behavior: Draws a menu page with a list of 25 entries. It draws the page
 *   title, two button captions, the list itself and a count out of 25. For the
 *   selected row it builds the title text, with a number that depends on a
 *   global mode for two special titles, refreshes the text panel when the row
 *   changed, and draws the panel, the description and an optional marker.
 * Evidence: func_0A7F80 returns the rectangle of a layout slot, func_127FB0
 *   looks a text up by number, func_0B3CF0 draws the list D_002F8698 and
 *   func_0B3C98 returns its selected row. The sibling body at 0x0CE790 builds
 *   the same list with 25 rows. The subject of the page (possibly the skill
 *   points) is not confirmed.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0C7C60; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0C7C60 */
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

extern char D_001E5088[];
extern char D_002F8280[];
extern unsigned char D_002F8690;
extern char D_002F8698[];
extern Panel D_002F8740;
extern Row *D_001D3A80;

extern void func_0A8320(int id, unsigned int color, float f);
extern int func_0A7F80(unsigned int id, Rect *out, float f);
extern int func_0A1EF8(Rect *r);
extern char *func_127FB0(int id);
extern void func_0A4008(short x, short y, char *text);
extern void func_0A4970(short x, short y, char *text, float sx, float sy);
extern void func_0A33D0(short x, short y, char *text, float sx, float sy);
extern void func_0A2528(unsigned char value);
extern void func_0B3CF0(void *list);
extern int sprintf(char *out, const char *format, ...);
extern void func_0A3138(short x, short y, char *text);
extern Row *func_0B3C98(void *list);
extern int func_025AC8(void);
extern void func_0A4D40(Panel *p);
extern void func_0A2518(unsigned int color);
extern void func_0A4D78(Panel *p);
extern void func_0A4718(short x, short y, char *text);
extern int func_129C58(int slot, Rect *r, unsigned int color);

void func_0C7C60(void)
{
    char count[16];
    Rect r;
    Row *row;

    func_0A8320(0x40, 0xFFFFFFFF, 0.0f);
    func_0A7F80(0x26F, &r, 0.0f);
    func_0A4008(func_0A1EF8(&r), r.bottom, func_127FB0(0x2CE));
    func_0A7F80(0x271, &r, 0.0f);
    func_0A4970(r.right, r.bottom, func_127FB0(0x1CA), 0.9f, 0.9f);
    func_0A7F80(0x26A, &r, 0.0f);
    func_0A33D0(r.left, r.bottom, func_127FB0(0x2CA), 0.9f, 0.9f);
    func_0A2528(0);
    func_0B3CF0(D_002F8698);
    func_0A2528(1);
    func_0A7F80(0x26E, &r, 0.0f);
    sprintf(count, D_001E5088, D_002F8690, 25);
    func_0A3138(r.left, r.bottom, count);
    row = func_0B3C98(D_002F8698);
    if (row == 0)
        return;
    if (row->title == 0xFDF) {
        if (func_025AC8())
            sprintf(D_002F8280, func_127FB0(0xFDF), 0x3B6);
        else
            sprintf(D_002F8280, func_127FB0(0xFDF), 0x258);
        D_002F8740.text = D_002F8280;
    } else if (row->title == 0xFE5) {
        if (func_025AC8())
            sprintf(D_002F8280, func_127FB0(0xFE5), 0x79E);
        else
            sprintf(D_002F8280, func_127FB0(0xFE5), 0x5FF);
        D_002F8740.text = D_002F8280;
    } else {
        D_002F8740.text = func_127FB0(row->title);
    }
    if (D_001D3A80 != row) {
        func_0A4D40(&D_002F8740);
        D_001D3A80 = row;
    }
    func_0A2518(0xFFFFFFFF);
    func_0A4D78(&D_002F8740);
    func_0A7F80(0x26C, &r, 0.0f);
    func_0A4718(r.right, r.bottom, func_127FB0(row->description));
    if (row->marker) {
        func_0A7F80(0x270, &r, 0.0f);
        func_129C58(0, &r, 0xFFFFFFFF);
    }
}
