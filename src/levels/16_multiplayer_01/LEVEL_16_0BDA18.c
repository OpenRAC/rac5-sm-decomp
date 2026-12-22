/* RAC5 role
 * Symbol: func_0BDA18
 * Name: DrawCollectionListPage
 * Kind: descriptive
 * Subsystem: Menus / List page
 * Confidence: medium
 * Behavior: Draws a menu page with a list of 25 entries. It draws the page
 *   title, two button captions, the list itself and a count out of 25. For the
 *   selected row it builds the title text, with a number that depends on a
 *   global mode for two special titles, refreshes the text panel when the row
 *   changed, and draws the panel, the description and an optional marker.
 * Evidence: func_09CDF8 returns the rectangle of a layout slot, func_10F330
 *   looks a text up by number, func_0A94B0 draws the list D_0027A858 and
 *   func_0A9458 returns its selected row. The sibling body at 0x0CE790 builds
 *   the same list with 25 rows. The subject of the page (possibly the skill
 *   points) is not confirmed.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0BDA18; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0BDA18 */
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

extern char D_001C91C8[];
extern char D_0027A440[];
extern unsigned char D_0027A850;
extern char D_0027A858[];
extern Panel D_0027A900;
extern Row *D_001B0CB0;

extern void func_09D198(int id, unsigned int color, float f);
extern int func_09CDF8(unsigned int id, Rect *out, float f);
extern int func_096D10(Rect *r);
extern char *func_10F330(int id);
extern void func_098E80(short x, short y, char *text);
extern void func_0997E8(short x, short y, char *text, float sx, float sy);
extern void func_098248(short x, short y, char *text, float sx, float sy);
extern void func_097370(unsigned char value);
extern void func_0A94B0(void *list);
extern int sprintf(char *out, const char *format, ...);
extern void func_097FB0(short x, short y, char *text);
extern Row *func_0A9458(void *list);
extern int func_025E60(void);
extern void func_099BB8(Panel *p);
extern void func_097360(unsigned int color);
extern void func_099BF0(Panel *p);
extern void func_099590(short x, short y, char *text);
extern int func_110EC8(int slot, Rect *r, unsigned int color);

void func_0BDA18(void)
{
    char count[16];
    Rect r;
    Row *row;

    func_09D198(0x40, 0xFFFFFFFF, 0.0f);
    func_09CDF8(0x26F, &r, 0.0f);
    func_098E80(func_096D10(&r), r.bottom, func_10F330(0x2CE));
    func_09CDF8(0x271, &r, 0.0f);
    func_0997E8(r.right, r.bottom, func_10F330(0x1CA), 0.9f, 0.9f);
    func_09CDF8(0x26A, &r, 0.0f);
    func_098248(r.left, r.bottom, func_10F330(0x2CA), 0.9f, 0.9f);
    func_097370(0);
    func_0A94B0(D_0027A858);
    func_097370(1);
    func_09CDF8(0x26E, &r, 0.0f);
    sprintf(count, D_001C91C8, D_0027A850, 25);
    func_097FB0(r.left, r.bottom, count);
    row = func_0A9458(D_0027A858);
    if (row == 0)
        return;
    if (row->title == 0xFDF) {
        if (func_025E60())
            sprintf(D_0027A440, func_10F330(0xFDF), 0x3B6);
        else
            sprintf(D_0027A440, func_10F330(0xFDF), 0x258);
        D_0027A900.text = D_0027A440;
    } else if (row->title == 0xFE5) {
        if (func_025E60())
            sprintf(D_0027A440, func_10F330(0xFE5), 0x79E);
        else
            sprintf(D_0027A440, func_10F330(0xFE5), 0x5FF);
        D_0027A900.text = D_0027A440;
    } else {
        D_0027A900.text = func_10F330(row->title);
    }
    if (D_001B0CB0 != row) {
        func_099BB8(&D_0027A900);
        D_001B0CB0 = row;
    }
    func_097360(0xFFFFFFFF);
    func_099BF0(&D_0027A900);
    func_09CDF8(0x26C, &r, 0.0f);
    func_099590(r.right, r.bottom, func_10F330(row->description));
    if (row->marker) {
        func_09CDF8(0x270, &r, 0.0f);
        func_110EC8(0, &r, 0xFFFFFFFF);
    }
}
