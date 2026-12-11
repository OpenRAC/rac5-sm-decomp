/* USA LEVEL_03.REL copy of the accepted LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_1B3E10.c
   (LEVEL_01.REL 0x1B3E10), placed at 0x1C8F00..+160. Calls and data
   use this module's local addresses; the comments below describe the original. */
struct Rec1B3E10 {
    char pad00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
};

struct Sub1B3E10 {
    char pad00[0x08];
    int w08;
    char pad0C[0x0C];
    float f18;
};

struct Hdr1B3E10 {
    char pad00[0x24];
    int tag24;
};

struct Obj1B3E10 {
    char pad00[0x40];
    struct Hdr1B3E10 *p40;
    char pad44[0x14];
    struct Sub1B3E10 *p58;
};

extern struct Rec1B3E10 *D_00221DC0[];

extern int func_1CA120(int a, int b, int c);
extern void func_0807B0(struct Obj1B3E10 *o, struct Rec1B3E10 *r, int c, int d, int e, int f, int g, int h, float x, float y, float z, float w);
void func_1B3E10(struct Obj1B3E10 *o, int b){ struct Sub1B3E10 *s; struct Rec1B3E10 *r;
    if (o->p40->tag24 != 0x63670C2B) {
        return;
    }
    s = o->p58;
    if (func_1CA120(s->w08, b, 0) == 0) {
        return;
    }

    s->f18 = 5.0f; r = D_00221DC0[0]; if (r != 0) { func_0807B0(o, r, 0, 0, 0, 0, 0, 1, r->f14, r->f18, r->f1C, r->f20); } }
