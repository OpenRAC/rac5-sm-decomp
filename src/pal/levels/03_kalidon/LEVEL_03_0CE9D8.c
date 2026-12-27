/* RAC5 role
 * Symbol: func_0CE9D8
 * Name: DrawListSelectionMarker
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: high
 * Behavior: Draws the list headed by 0x1700 with hints 0x15FB and 0x172F. Shows a
 *   marker only for a flagged selection.
 * Evidence: func_0BA1F0 supplies the index into D_0021B498. A nonzero final word
 *   enables func_132520 at rectangle 0x1C2.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0CF7C0
 */
struct Loc0CEBF0 {
    short h0;
    short pad2[3];
    unsigned short h8;
    unsigned short padA;
    unsigned short hC;
    unsigned short padE;
};

struct Rec0CEBF0 {
    char pad0[0xD4];
    int idx;
};

struct Ent0CEBF0 {
    int w0;
    int w4;
    int w8;
    int wC;
};

extern char D_00347768[];
extern struct Ent0CEBF0 D_0021B498[];
extern void func_0AE828(int a, unsigned int b, float f);
extern void func_0AE488(int id, struct Loc0CEBF0 *out, float f);
extern int func_0A8400(struct Loc0CEBF0 *l);
extern int func_130878(int id);
extern void func_0AA510(short a, short b, int c);
extern void func_0AAC20(short a, short b, int c);
extern void func_0A9640(short a, short b, int c);
extern void func_0A8A30(int a);
extern void func_0BA248(char *p);
extern int func_0BA1F0(char *p);
extern void func_132520(int a, struct Loc0CEBF0 *l, unsigned int c);

void func_0CE9D8(void)
{
    struct Loc0CEBF0 l;
    int r;
    short a;
    short b;

    func_0AE828(0x2E, 0xFFFFFFFF, 0.0f);
    func_0AE488(0x1C3, &l, 0.0f);
    a = func_0A8400(&l);
    b = l.hC;
    func_0AA510(a, b, func_130878(0x1700));
    func_0AE488(0x1C4, &l, 0.0f);
    a = l.h8;
    b = l.hC;
    func_0AAC20(a, b, func_130878(0x15FB));
    func_0AE488(0x1BF, &l, 0.0f);
    b = l.hC;
    a = l.h0;
    func_0A9640(a, b, func_130878(0x172F));
    func_0A8A30(0);
    func_0BA248(D_00347768);
    func_0A8A30(1);
    r = func_0BA1F0(D_00347768);
    if (r != 0) {
        if (((struct Ent0CEBF0 *)((((struct Rec0CEBF0 *)r)->idx << 4) + (int)D_0021B498))->wC != 0) {
            func_0AE488(0x1C2, &l, 0.0f);
            func_132520(0, &l, 0xFFFFFFFF);
        }
    }
}
