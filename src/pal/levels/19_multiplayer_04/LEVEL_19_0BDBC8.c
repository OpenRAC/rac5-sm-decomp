/* RAC5 role
 * Symbol: func_0BDBC8
 * Name: DrawListSelectionMarker
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: high
 * Behavior: Draws the list headed by 0x1700 with hints 0x15FB and 0x172F. Shows a
 *   marker only for a flagged selection.
 * Evidence: func_0A8D30 supplies the index into D_001B1E48. A nonzero final word
 *   enables func_111568 at rectangle 0x1C2.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0BE920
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

extern char D_0027AAE8[];
extern struct Ent0CEBF0 D_001B1E48[];
extern void func_09CA28(int a, unsigned int b, float f);
extern void func_09C688(int id, struct Loc0CEBF0 *out, float f);
extern int func_0965A0(struct Loc0CEBF0 *l);
extern int func_10F9D0(int id);
extern void func_098710(short a, short b, int c);
extern void func_098E20(short a, short b, int c);
extern void func_097840(short a, short b, int c);
extern void func_096C00(int a);
extern void func_0A8D88(char *p);
extern int func_0A8D30(char *p);
extern void func_111568(int a, struct Loc0CEBF0 *l, unsigned int c);

void func_0BDBC8(void)
{
    struct Loc0CEBF0 l;
    int r;
    short a;
    short b;

    func_09CA28(0x2E, 0xFFFFFFFF, 0.0f);
    func_09C688(0x1C3, &l, 0.0f);
    a = func_0965A0(&l);
    b = l.hC;
    func_098710(a, b, func_10F9D0(0x1700));
    func_09C688(0x1C4, &l, 0.0f);
    a = l.h8;
    b = l.hC;
    func_098E20(a, b, func_10F9D0(0x15FB));
    func_09C688(0x1BF, &l, 0.0f);
    b = l.hC;
    a = l.h0;
    func_097840(a, b, func_10F9D0(0x172F));
    func_096C00(0);
    func_0A8D88(D_0027AAE8);
    func_096C00(1);
    r = func_0A8D30(D_0027AAE8);
    if (r != 0) {
        if (((struct Ent0CEBF0 *)((((struct Rec0CEBF0 *)r)->idx << 4) + (int)D_001B1E48))->wC != 0) {
            func_09C688(0x1C2, &l, 0.0f);
            func_111568(0, &l, 0xFFFFFFFF);
        }
    }
}
