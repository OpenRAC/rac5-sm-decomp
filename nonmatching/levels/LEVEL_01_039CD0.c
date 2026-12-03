/* USA LEVEL_01.REL:0x039CD0, retained 308-byte C attempt (3 December 2026); no matching credit.
 * Pinned route: 308 bytes, 59/77 equal words. Retail loads the two record
 * indexes back to back and keeps the link pointer, the record size and the
 * other pointer in different registers; every source variant tried compiled to
 * the same code.
 * Reopen with the original record types.
 */
typedef struct G G;
struct G {
    char pad_00[0x10];
    int i10;
    int i14;
};

typedef struct F F;
struct F {
    char pad_00[0x20];
    G *arr20[1];
};

typedef struct E E;
struct E {
    char pad_00[4];
    F *f4;
};

typedef struct Q Q;
struct Q {
    char pad_00[4];
    int i4;
};

typedef struct P48 P48;
struct P48 {
    char pad_00[0xC];
    int i0C;
    int i10;
    char pad_14[0xD4 - 0x14];
    void *dD4;
    void *dD8;
    char pad_DC[0xE4 - 0xDC];
    void *dE4;
};

typedef struct Ptr Ptr;
struct Ptr {
    char pad_00[0x40];
    Q *q40;
    unsigned char b44;
    char pad_45[3];
    P48 *p48;
};

typedef struct Rec Rec;
struct Rec {
    char pad_000[0x59C];
    Ptr *o59C;
    char pad_5A0[4];
    Ptr *link;
    char pad_5A8[0x9CD - 0x5A8];
    unsigned char b9CD;
    char pad_9CE[0xFF0 - 0x9CE];
    char tailFF0[0x20];
};

extern char D_039AC8[];
extern void func_039B58(Rec *r, int a1);
extern void func_08C420(void *o, int v);
extern int func_08C078(void *o, int a1, void *out, int idx, int flag);

void func_039CD0(int a0, Rec *r)
{
    Ptr *link;
    Ptr *other;
    E *s0;
    E *s3;
    int s2;
    G *o;
    G *o2;

    link = r->link;
    if (link != 0 && r->b9CD != 0) {
        other = r->o59C;
        s0 = (E *)(link->q40->i4 + link->b44 * 52);
        s3 = (E *)(other->q40->i4 + other->b44 * 52);
        s2 = other->p48->i0C;
        func_08C420(link->p48, 0);
        o = s0->f4->arr20[0];
        if (o->i10 != 0) {
            if (s2 == 0) {
                do { func_08C078(o, 0, r->tailFF0, 0x20, 1); } while (0);
            } else {
                o2 = s3->f4->arr20[s2];
                func_08C078(o, o2->i14, r->tailFF0, 0x20, 1);
            }
            r->link->p48->dD4 = D_039AC8;
            r->link->p48->dD8 = r;
            r->link->p48->dE4 = r->tailFF0;
        }
    }
    func_039B58(r, a0);
}
