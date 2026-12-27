/* RAC5 role
 * Symbol: func_0C5A28
 * Name: DrawListSelectionMarker
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: high
 * Behavior: Draws the list headed by 0x1700 with hints 0x15FB and 0x172F. Shows a
 *   marker only for a flagged selection.
 * Evidence: func_0B11A0 supplies the index into D_001D6218. A nonzero final word
 *   enables func_1258D0 at rectangle 0x1C2.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0C67A0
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

extern char D_002FDD28[];
extern struct Ent0CEBF0 D_001D6218[];
extern void func_0A5818(int a, unsigned int b, float f);
extern void func_0A5478(int id, struct Loc0CEBF0 *out, float f);
extern int func_09F3F0(struct Loc0CEBF0 *l);
extern int func_123C28(int id);
extern void func_0A1500(short a, short b, int c);
extern void func_0A1C10(short a, short b, int c);
extern void func_0A0630(short a, short b, int c);
extern void func_09FA20(int a);
extern void func_0B11F8(char *p);
extern int func_0B11A0(char *p);
extern void func_1258D0(int a, struct Loc0CEBF0 *l, unsigned int c);

void func_0C5A28(void)
{
    struct Loc0CEBF0 l;
    int r;
    short a;
    short b;

    func_0A5818(0x2E, 0xFFFFFFFF, 0.0f);
    func_0A5478(0x1C3, &l, 0.0f);
    a = func_09F3F0(&l);
    b = l.hC;
    func_0A1500(a, b, func_123C28(0x1700));
    func_0A5478(0x1C4, &l, 0.0f);
    a = l.h8;
    b = l.hC;
    func_0A1C10(a, b, func_123C28(0x15FB));
    func_0A5478(0x1BF, &l, 0.0f);
    b = l.hC;
    a = l.h0;
    func_0A0630(a, b, func_123C28(0x172F));
    func_09FA20(0);
    func_0B11F8(D_002FDD28);
    func_09FA20(1);
    r = func_0B11A0(D_002FDD28);
    if (r != 0) {
        if (((struct Ent0CEBF0 *)((((struct Rec0CEBF0 *)r)->idx << 4) + (int)D_001D6218))->wC != 0) {
            func_0A5478(0x1C2, &l, 0.0f);
            func_1258D0(0, &l, 0xFFFFFFFF);
        }
    }
}
