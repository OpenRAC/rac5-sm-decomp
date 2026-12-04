/* LEVEL_10:0x1ADD90 -- placement copy of LEVEL_01_1A3BE8.c: finds nearby objects, triggers their callbacks and plays an effect for each. */
typedef struct DamageInfo {
    int kind;
    float damage;
    int element;
    int hitClass;
} DamageInfo;

typedef struct DamageTable {
    char pad_00[0xEF0];
    DamageInfo entry239;
} DamageTable;

typedef struct Cb {
    char pad_00[0x20];
    int (*fn)(void *self, int a, float f, int b, int c, int d, void *e);
} Cb;

typedef struct Own {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[0x1C];
    void **req;
} Own;

typedef struct Tgt {
    char pad_00[0x40];
    Cb *cb;
    char pad_44[0x20];
    unsigned flags;
} Tgt;

typedef struct Ent {
    char pad_00[0x14];
    float f_14;
    float f_18;
    float f_1C;
    float f_20;
} Ent;

/* The attack damage table: 259 entries of 16 bytes (kind, damage, element, hit class). */
extern DamageTable D_00221CE8;

extern unsigned int func_01BA68(void *out, int capacity, const void *position,
                               int include, int exclude, float range,
                               int filter, int shape);
extern Ent *func_023BA0(int a);
extern void func_081000(Own *o, Ent *e, int a, int b, int c, int d, int e2, int f, float f0, float f1, float f2, float f3);
extern void func_080DE0(Tgt *t, float *v, int a, int b);
extern int func_015F60(void *a, int b, Tgt *t, int c);
extern void func_0EF270(int a, float *v);

void func_1ADD90(Own *o)
{
    Tgt *buf[16];
    float vec[4];
    unsigned i;
    unsigned n;
    Tgt *t;
    Cb *cb;
    DamageInfo *s;
    DamageTable *g;
    Ent *e;
    int res;
    float f;
    float h;

    n = func_01BA68(buf, 16, o->pos, 0x129, 0x101, 15.0f, 2, 1);
    e = func_023BA0(5);
    if (e) {
        func_081000(o, e, 0, 0, 0, 0, 0, 1, e->f_14, e->f_18, e->f_1C, e->f_20);
    }
    for (i = 0; i < n; i++) {
        h = 0.5f;
        t = buf[i];
        if (t->cb->fn != 0) {
            if (t->flags & 0x200) {
                func_080DE0(t, vec, 0, 0);
                cb = t->cb;
                if (cb->fn == 0) {
                    res = -1;
                } else {
                    g = &D_00221CE8;
                    s = &g->entry239;
                    if (s->kind < 0) {
                        f = s->damage;
                    } else if (s->kind < 2) {
                        f = s->damage;
                    } else if (s->kind == 2) {
                        f = s->damage * h;
                    } else {
                        f = s->damage;
                    }
                    res = cb->fn(t, s->element, f, s->hitClass, 0, 0, o);
                }
                func_015F60(*o->req, 0xF, t, res);
                func_0EF270(0x23, vec);
            }
        }
    }
}
