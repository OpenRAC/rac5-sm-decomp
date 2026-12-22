/* RAC5 role
 * Symbol: func_0C5150
 * Name: DrawCollectionListPage
 * Kind: descriptive
 * Subsystem: Menus / List page
 * Confidence: medium
 * Behavior: Draws a menu page with a list of 25 entries. It draws the page
 *   title, two button captions, the list itself and a count out of 25. For the
 *   selected row it builds the title text, with a number that depends on a
 *   global mode for two special titles, refreshes the text panel when the row
 *   changed, and draws the panel, the description and an optional marker.
 * Evidence: func_0A5478 returns the rectangle of a layout slot, func_123C28
 *   looks a text up by number, func_0B11F8 draws the list D_002FDC18 and
 *   func_0B11A0 returns its selected row. The sibling body at 0x0CE790 builds
 *   the same list with 25 rows. The subject of the page (possibly the skill
 *   points) is not confirmed.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0C5150; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0C5150 */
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

extern char D_001E7488[];
extern char D_002FD800[];
extern unsigned char D_002FDC10;
extern char D_002FDC18[];
extern Panel D_002FDCC0;
extern Row *D_001D6200;

extern void func_0A5818(int id, unsigned int color, float f);
extern int func_0A5478(unsigned int id, Rect *out, float f);
extern int func_09F3F0(Rect *r);
extern char *func_123C28(int id);
extern void func_0A1500(short x, short y, char *text);
extern void func_0A1E68(short x, short y, char *text, float sx, float sy);
extern void func_0A08C8(short x, short y, char *text, float sx, float sy);
extern void func_09FA20(unsigned char value);
extern void func_0B11F8(void *list);
extern int sprintf(char *out, const char *format, ...);
extern void func_0A0630(short x, short y, char *text);
extern Row *func_0B11A0(void *list);
extern int func_025FC0(void);
extern void func_0A2238(Panel *p);
extern void func_09FA10(unsigned int color);
extern void func_0A2270(Panel *p);
extern void func_0A1C10(short x, short y, char *text);
extern int func_1258D0(int slot, Rect *r, unsigned int color);

void func_0C5150(void)
{
    char count[16];
    Rect r;
    Row *row;

    func_0A5818(0x40, 0xFFFFFFFF, 0.0f);
    func_0A5478(0x26F, &r, 0.0f);
    func_0A1500(func_09F3F0(&r), r.bottom, func_123C28(0x2CE));
    func_0A5478(0x271, &r, 0.0f);
    func_0A1E68(r.right, r.bottom, func_123C28(0x1CA), 0.9f, 0.9f);
    func_0A5478(0x26A, &r, 0.0f);
    func_0A08C8(r.left, r.bottom, func_123C28(0x2CA), 0.9f, 0.9f);
    func_09FA20(0);
    func_0B11F8(D_002FDC18);
    func_09FA20(1);
    func_0A5478(0x26E, &r, 0.0f);
    sprintf(count, D_001E7488, D_002FDC10, 25);
    func_0A0630(r.left, r.bottom, count);
    row = func_0B11A0(D_002FDC18);
    if (row == 0)
        return;
    if (row->title == 0xFDF) {
        if (func_025FC0())
            sprintf(D_002FD800, func_123C28(0xFDF), 0x3B6);
        else
            sprintf(D_002FD800, func_123C28(0xFDF), 0x258);
        D_002FDCC0.text = D_002FD800;
    } else if (row->title == 0xFE5) {
        if (func_025FC0())
            sprintf(D_002FD800, func_123C28(0xFE5), 0x79E);
        else
            sprintf(D_002FD800, func_123C28(0xFE5), 0x5FF);
        D_002FDCC0.text = D_002FD800;
    } else {
        D_002FDCC0.text = func_123C28(row->title);
    }
    if (D_001D6200 != row) {
        func_0A2238(&D_002FDCC0);
        D_001D6200 = row;
    }
    func_09FA10(0xFFFFFFFF);
    func_0A2270(&D_002FDCC0);
    func_0A5478(0x26C, &r, 0.0f);
    func_0A1C10(r.right, r.bottom, func_123C28(row->description));
    if (row->marker) {
        func_0A5478(0x270, &r, 0.0f);
        func_1258D0(0, &r, 0xFFFFFFFF);
    }
}
