/* RAC5 role
 * Symbol: func_0D4488
 * Name: DrawListSelectionMarker
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: high
 * Behavior: Draws the list headed by 0x1700 with hints 0x15FB and 0x172F. Shows a
 *   marker only for a flagged selection.
 * Evidence: func_0BFBE8 supplies the index into D_0021C2D8. A nonzero final word
 *   enables func_1405D8 at rectangle 0x1C2.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0D5270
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

extern char D_003470E8[];
extern struct Ent0CEBF0 D_0021C2D8[];
extern void func_0B3CF8(int a, unsigned int b, float f);
extern void func_0B3958(int id, struct Loc0CEBF0 *out, float f);
extern int func_0AD890(struct Loc0CEBF0 *l);
extern int func_13E930(int id);
extern void func_0AF9E0(short a, short b, int c);
extern void func_0B00F0(short a, short b, int c);
extern void func_0AEB10(short a, short b, int c);
extern void func_0ADF00(int a);
extern void func_0BFC40(char *p);
extern int func_0BFBE8(char *p);
extern void func_1405D8(int a, struct Loc0CEBF0 *l, unsigned int c);

void func_0D4488(void)
{
    struct Loc0CEBF0 l;
    int r;
    short a;
    short b;

    func_0B3CF8(0x2E, 0xFFFFFFFF, 0.0f);
    func_0B3958(0x1C3, &l, 0.0f);
    a = func_0AD890(&l);
    b = l.hC;
    func_0AF9E0(a, b, func_13E930(0x1700));
    func_0B3958(0x1C4, &l, 0.0f);
    a = l.h8;
    b = l.hC;
    func_0B00F0(a, b, func_13E930(0x15FB));
    func_0B3958(0x1BF, &l, 0.0f);
    b = l.hC;
    a = l.h0;
    func_0AEB10(a, b, func_13E930(0x172F));
    func_0ADF00(0);
    func_0BFC40(D_003470E8);
    func_0ADF00(1);
    r = func_0BFBE8(D_003470E8);
    if (r != 0) {
        if (((struct Ent0CEBF0 *)((((struct Rec0CEBF0 *)r)->idx << 4) + (int)D_0021C2D8))->wC != 0) {
            func_0B3958(0x1C2, &l, 0.0f);
            func_1405D8(0, &l, 0xFFFFFFFF);
        }
    }
}
