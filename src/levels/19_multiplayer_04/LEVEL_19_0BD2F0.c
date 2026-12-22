/* RAC5 role
 * Symbol: func_0BD2F0
 * Name: DrawCollectionListPage
 * Kind: descriptive
 * Subsystem: Menus / List page
 * Confidence: medium
 * Behavior: Draws a menu page with a list of 25 entries. It draws the page
 *   title, two button captions, the list itself and a count out of 25. For the
 *   selected row it builds the title text, with a number that depends on a
 *   global mode for two special titles, refreshes the text panel when the row
 *   changed, and draws the panel, the description and an optional marker.
 * Evidence: func_09C688 returns the rectangle of a layout slot, func_10F9D0
 *   looks a text up by number, func_0A8D88 draws the list D_0027A9D8 and
 *   func_0A8D30 returns its selected row. The sibling body at 0x0CE790 builds
 *   the same list with 25 rows. The subject of the page (possibly the skill
 *   points) is not confirmed.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0BD2F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0BD2F0 */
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

extern char D_001CA3C8[];
extern char D_0027A5C0[];
extern unsigned char D_0027A9D0;
extern char D_0027A9D8[];
extern Panel D_0027AA80;
extern Row *D_001B1E30;

extern void func_09CA28(int id, unsigned int color, float f);
extern int func_09C688(unsigned int id, Rect *out, float f);
extern int func_0965A0(Rect *r);
extern char *func_10F9D0(int id);
extern void func_098710(short x, short y, char *text);
extern void func_099078(short x, short y, char *text, float sx, float sy);
extern void func_097AD8(short x, short y, char *text, float sx, float sy);
extern void func_096C00(unsigned char value);
extern void func_0A8D88(void *list);
extern int sprintf(char *out, const char *format, ...);
extern void func_097840(short x, short y, char *text);
extern Row *func_0A8D30(void *list);
extern int func_025A08(void);
extern void func_099448(Panel *p);
extern void func_096BF0(unsigned int color);
extern void func_099480(Panel *p);
extern void func_098E20(short x, short y, char *text);
extern int func_111568(int slot, Rect *r, unsigned int color);

void func_0BD2F0(void)
{
    char count[16];
    Rect r;
    Row *row;

    func_09CA28(0x40, 0xFFFFFFFF, 0.0f);
    func_09C688(0x26F, &r, 0.0f);
    func_098710(func_0965A0(&r), r.bottom, func_10F9D0(0x2CE));
    func_09C688(0x271, &r, 0.0f);
    func_099078(r.right, r.bottom, func_10F9D0(0x1CA), 0.9f, 0.9f);
    func_09C688(0x26A, &r, 0.0f);
    func_097AD8(r.left, r.bottom, func_10F9D0(0x2CA), 0.9f, 0.9f);
    func_096C00(0);
    func_0A8D88(D_0027A9D8);
    func_096C00(1);
    func_09C688(0x26E, &r, 0.0f);
    sprintf(count, D_001CA3C8, D_0027A9D0, 25);
    func_097840(r.left, r.bottom, count);
    row = func_0A8D30(D_0027A9D8);
    if (row == 0)
        return;
    if (row->title == 0xFDF) {
        if (func_025A08())
            sprintf(D_0027A5C0, func_10F9D0(0xFDF), 0x3B6);
        else
            sprintf(D_0027A5C0, func_10F9D0(0xFDF), 0x258);
        D_0027AA80.text = D_0027A5C0;
    } else if (row->title == 0xFE5) {
        if (func_025A08())
            sprintf(D_0027A5C0, func_10F9D0(0xFE5), 0x79E);
        else
            sprintf(D_0027A5C0, func_10F9D0(0xFE5), 0x5FF);
        D_0027AA80.text = D_0027A5C0;
    } else {
        D_0027AA80.text = func_10F9D0(row->title);
    }
    if (D_001B1E30 != row) {
        func_099448(&D_0027AA80);
        D_001B1E30 = row;
    }
    func_096BF0(0xFFFFFFFF);
    func_099480(&D_0027AA80);
    func_09C688(0x26C, &r, 0.0f);
    func_098E20(r.right, r.bottom, func_10F9D0(row->description));
    if (row->marker) {
        func_09C688(0x270, &r, 0.0f);
        func_111568(0, &r, 0xFFFFFFFF);
    }
}
