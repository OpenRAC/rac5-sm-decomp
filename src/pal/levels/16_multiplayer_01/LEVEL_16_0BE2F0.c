/* RAC5 role
 * Symbol: func_0BE2F0
 * Name: DrawListSelectionMarker
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: high
 * Behavior: Draws the list headed by 0x1700 with hints 0x15FB and 0x172F. Shows a
 *   marker only for a flagged selection.
 * Evidence: func_0A9458 supplies the index into D_001B0CC8. A nonzero final word
 *   enables func_110EC8 at rectangle 0x1C2.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0BF048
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

extern char D_0027A968[];
extern struct Ent0CEBF0 D_001B0CC8[];
extern void func_09D198(int a, unsigned int b, float f);
extern void func_09CDF8(int id, struct Loc0CEBF0 *out, float f);
extern int func_096D10(struct Loc0CEBF0 *l);
extern int func_10F330(int id);
extern void func_098E80(short a, short b, int c);
extern void func_099590(short a, short b, int c);
extern void func_097FB0(short a, short b, int c);
extern void func_097370(int a);
extern void func_0A94B0(char *p);
extern int func_0A9458(char *p);
extern void func_110EC8(int a, struct Loc0CEBF0 *l, unsigned int c);

void func_0BE2F0(void)
{
    struct Loc0CEBF0 l;
    int r;
    short a;
    short b;

    func_09D198(0x2E, 0xFFFFFFFF, 0.0f);
    func_09CDF8(0x1C3, &l, 0.0f);
    a = func_096D10(&l);
    b = l.hC;
    func_098E80(a, b, func_10F330(0x1700));
    func_09CDF8(0x1C4, &l, 0.0f);
    a = l.h8;
    b = l.hC;
    func_099590(a, b, func_10F330(0x15FB));
    func_09CDF8(0x1BF, &l, 0.0f);
    b = l.hC;
    a = l.h0;
    func_097FB0(a, b, func_10F330(0x172F));
    func_097370(0);
    func_0A94B0(D_0027A968);
    func_097370(1);
    r = func_0A9458(D_0027A968);
    if (r != 0) {
        if (((struct Ent0CEBF0 *)((((struct Rec0CEBF0 *)r)->idx << 4) + (int)D_001B0CC8))->wC != 0) {
            func_09CDF8(0x1C2, &l, 0.0f);
            func_110EC8(0, &l, 0xFFFFFFFF);
        }
    }
}
