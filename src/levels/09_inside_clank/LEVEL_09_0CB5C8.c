/* RAC5 role
 * Symbol: func_0CB5C8
 * Name: DrawCollectionListPage
 * Kind: descriptive
 * Subsystem: Menus / List page
 * Confidence: medium
 * Behavior: Draws a menu page with a list of 25 entries. It draws the page
 *   title, two button captions, the list itself and a count out of 25. For the
 *   selected row it builds the title text, with a number that depends on a
 *   global mode for two special titles, refreshes the text panel when the row
 *   changed, and draws the panel, the description and an optional marker.
 * Evidence: func_0AB9B8 returns the rectangle of a layout slot, func_12B448
 *   looks a text up by number, func_0B7710 draws the list D_00313F58 and
 *   func_0B76B8 returns its selected row. The sibling body at 0x0CE790 builds
 *   the same list with 25 rows. The subject of the page (possibly the skill
 *   points) is not confirmed.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0CB5C8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0CB5C8 */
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

extern char D_001FDF08[];
extern char D_00313B40[];
extern unsigned char D_00313F50;
extern char D_00313F58[];
extern Panel D_00314000;
extern Row *D_001ECC00;

extern void func_0ABD58(int id, unsigned int color, float f);
extern int func_0AB9B8(unsigned int id, Rect *out, float f);
extern int func_0A5930(Rect *r);
extern char *func_12B448(int id);
extern void func_0A7A40(short x, short y, char *text);
extern void func_0A83A8(short x, short y, char *text, float sx, float sy);
extern void func_0A6E08(short x, short y, char *text, float sx, float sy);
extern void func_0A5F60(unsigned char value);
extern void func_0B7710(void *list);
extern int sprintf(char *out, const char *format, ...);
extern void func_0A6B70(short x, short y, char *text);
extern Row *func_0B76B8(void *list);
extern int func_027298(void);
extern void func_0A8778(Panel *p);
extern void func_0A5F50(unsigned int color);
extern void func_0A87B0(Panel *p);
extern void func_0A8150(short x, short y, char *text);
extern int func_12D0F0(int slot, Rect *r, unsigned int color);

void func_0CB5C8(void)
{
    char count[16];
    Rect r;
    Row *row;

    func_0ABD58(0x40, 0xFFFFFFFF, 0.0f);
    func_0AB9B8(0x26F, &r, 0.0f);
    func_0A7A40(func_0A5930(&r), r.bottom, func_12B448(0x2CE));
    func_0AB9B8(0x271, &r, 0.0f);
    func_0A83A8(r.right, r.bottom, func_12B448(0x1CA), 0.9f, 0.9f);
    func_0AB9B8(0x26A, &r, 0.0f);
    func_0A6E08(r.left, r.bottom, func_12B448(0x2CA), 0.9f, 0.9f);
    func_0A5F60(0);
    func_0B7710(D_00313F58);
    func_0A5F60(1);
    func_0AB9B8(0x26E, &r, 0.0f);
    sprintf(count, D_001FDF08, D_00313F50, 25);
    func_0A6B70(r.left, r.bottom, count);
    row = func_0B76B8(D_00313F58);
    if (row == 0)
        return;
    if (row->title == 0xFDF) {
        if (func_027298())
            sprintf(D_00313B40, func_12B448(0xFDF), 0x3B6);
        else
            sprintf(D_00313B40, func_12B448(0xFDF), 0x258);
        D_00314000.text = D_00313B40;
    } else if (row->title == 0xFE5) {
        if (func_027298())
            sprintf(D_00313B40, func_12B448(0xFE5), 0x79E);
        else
            sprintf(D_00313B40, func_12B448(0xFE5), 0x5FF);
        D_00314000.text = D_00313B40;
    } else {
        D_00314000.text = func_12B448(row->title);
    }
    if (D_001ECC00 != row) {
        func_0A8778(&D_00314000);
        D_001ECC00 = row;
    }
    func_0A5F50(0xFFFFFFFF);
    func_0A87B0(&D_00314000);
    func_0AB9B8(0x26C, &r, 0.0f);
    func_0A8150(r.right, r.bottom, func_12B448(row->description));
    if (row->marker) {
        func_0AB9B8(0x270, &r, 0.0f);
        func_12D0F0(0, &r, 0xFFFFFFFF);
    }
}
