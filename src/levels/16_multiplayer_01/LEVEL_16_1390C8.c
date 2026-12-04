/* Advance the attack state and deliver the contact event once. */
struct Tgt1390C8;
struct Obj1390C8;

struct Vt1390C8 {
    char pad00[0x20];
    int (*fn20)(struct Tgt1390C8 *target, int event, int kind,
                float *position, void *contact, struct Obj1390C8 *source,
                float strength);
};

struct Tgt1390C8 {
    char pad00[0x40];
    struct Vt1390C8 *vt;
};

struct St1390C8 {
    char pad00[0x50];
    int cnt50;
    char pad54[0x08];
    struct Tgt1390C8 *tgt;
    char pad60[0x12];
    unsigned char flag72;
};

struct Obj1390C8 {
    char pad00[0x30];
    float pos30[3];
    char pad3C[9];
    unsigned char b45;
    char pad46[0x12];
    struct St1390C8 *st;
};

struct Row1390C8 {
    char pad00[0x10];
    float f10;
    char pad14[0x0C];
};

extern int D_001D04A0;
extern struct Row1390C8 D_001CECD0[];

extern float func_06FB28(void *o);
struct Obj013D40;
struct Obj;
struct A;
extern int func_013D40(struct Obj013D40 *, struct Obj013D40 *, float, float, float);
extern int func_06FB50(struct Obj *o, int flag);
extern int func_139988(struct A *o);
extern void func_1394D0(void *o, unsigned char current, unsigned char kind);

void func_1390C8(struct Obj1390C8 *o)
{
    struct St1390C8 *st;
    int idx;
    int r;

    st = o->st;
    st->cnt50 = st->cnt50 + 1;
    if (st->flag72 == 0) {
        if (func_06FB28(o) > 0.8333333f) {
            if (func_013D40((struct Obj013D40 *)o, (struct Obj013D40 *)st->tgt, 1.2f, 4.0f, 0.8660254f) != 0) {
                idx = D_001D04A0 - 0x10;
                st->tgt->vt->fn20(st->tgt, 2, 1, o->pos30, 0, o, D_001CECD0[idx].f10);
                st->flag72 = 1;
            }
        }
    }
    if (func_06FB50((struct Obj *)o, 0) != 0) {
        r = func_139988((struct A *)o);
        if (r == 0xD) {
            func_1394D0(o, o->b45, 0xE);
        } else {
            func_1394D0(o, o->b45, r);
        }
    }
}
