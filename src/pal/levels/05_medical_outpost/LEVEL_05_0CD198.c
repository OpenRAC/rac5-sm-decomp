/* RAC5 role
 * Symbol: func_0CD198
 * Name: DrawListSelectionMarker
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: high
 * Behavior: Draws the list headed by 0x1700 with hints 0x15FB and 0x172F. Shows a
 *   marker only for a flagged selection.
 * Evidence: func_0B89B0 supplies the index into D_001F2198. A nonzero final word
 *   enables func_12FAD0 at rectangle 0x1C2.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0CDF70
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

extern char D_003187A8[];
extern struct Ent0CEBF0 D_001F2198[];
extern void func_0AD068(int a, unsigned int b, float f);
extern void func_0ACCC8(int id, struct Loc0CEBF0 *out, float f);
extern int func_0A6C40(struct Loc0CEBF0 *l);
extern int func_12DE28(int id);
extern void func_0A8D50(short a, short b, int c);
extern void func_0A9460(short a, short b, int c);
extern void func_0A7E80(short a, short b, int c);
extern void func_0A7270(int a);
extern void func_0B8A08(char *p);
extern int func_0B89B0(char *p);
extern void func_12FAD0(int a, struct Loc0CEBF0 *l, unsigned int c);

void func_0CD198(void)
{
    struct Loc0CEBF0 l;
    int r;
    short a;
    short b;

    func_0AD068(0x2E, 0xFFFFFFFF, 0.0f);
    func_0ACCC8(0x1C3, &l, 0.0f);
    a = func_0A6C40(&l);
    b = l.hC;
    func_0A8D50(a, b, func_12DE28(0x1700));
    func_0ACCC8(0x1C4, &l, 0.0f);
    a = l.h8;
    b = l.hC;
    func_0A9460(a, b, func_12DE28(0x15FB));
    func_0ACCC8(0x1BF, &l, 0.0f);
    b = l.hC;
    a = l.h0;
    func_0A7E80(a, b, func_12DE28(0x172F));
    func_0A7270(0);
    func_0B8A08(D_003187A8);
    func_0A7270(1);
    r = func_0B89B0(D_003187A8);
    if (r != 0) {
        if (((struct Ent0CEBF0 *)((((struct Rec0CEBF0 *)r)->idx << 4) + (int)D_001F2198))->wC != 0) {
            func_0ACCC8(0x1C2, &l, 0.0f);
            func_12FAD0(0, &l, 0xFFFFFFFF);
        }
    }
}
