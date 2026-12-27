/* RAC5 role
 * Symbol: func_0BD138
 * Name: DrawListSelectionMarker
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: high
 * Behavior: Draws the list headed by 0x1700 with hints 0x15FB and 0x172F. Shows a
 *   marker only for a flagged selection.
 * Evidence: func_0A88B0 supplies the index into D_00162198. A nonzero final word
 *   enables func_10B628 at rectangle 0x1C2.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0BDEB0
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

extern char D_002824A8[];
extern struct Ent0CEBF0 D_00162198[];
extern void func_09D0B8(int a, unsigned int b, float f);
extern void func_09CD18(int id, struct Loc0CEBF0 *out, float f);
extern int func_096C90(struct Loc0CEBF0 *l);
extern int func_109980(int id);
extern void func_098DA0(short a, short b, int c);
extern void func_0994B0(short a, short b, int c);
extern void func_097ED0(short a, short b, int c);
extern void func_0972C0(int a);
extern void func_0A8908(char *p);
extern int func_0A88B0(char *p);
extern void func_10B628(int a, struct Loc0CEBF0 *l, unsigned int c);

void func_0BD138(void)
{
    struct Loc0CEBF0 l;
    int r;
    short a;
    short b;

    func_09D0B8(0x2E, 0xFFFFFFFF, 0.0f);
    func_09CD18(0x1C3, &l, 0.0f);
    a = func_096C90(&l);
    b = l.hC;
    func_098DA0(a, b, func_109980(0x1700));
    func_09CD18(0x1C4, &l, 0.0f);
    a = l.h8;
    b = l.hC;
    func_0994B0(a, b, func_109980(0x15FB));
    func_09CD18(0x1BF, &l, 0.0f);
    b = l.hC;
    a = l.h0;
    func_097ED0(a, b, func_109980(0x172F));
    func_0972C0(0);
    func_0A8908(D_002824A8);
    func_0972C0(1);
    r = func_0A88B0(D_002824A8);
    if (r != 0) {
        if (((struct Ent0CEBF0 *)((((struct Rec0CEBF0 *)r)->idx << 4) + (int)D_00162198))->wC != 0) {
            func_09CD18(0x1C2, &l, 0.0f);
            func_10B628(0, &l, 0xFFFFFFFF);
        }
    }
}
