typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Tgt {
    char pad00[0x40];
    int *type;
} Tgt;

typedef struct Ctrl {
    Tgt *cur;
    char pad04[0x10C];
    int sub110;
    char pad114[0x24];
    Vec3 v138;
    int m144;
    int m148;
} Ctrl;

typedef struct Mob {
    char pad00[0x20];
    Vec3 v20;
    char pad2C[0x2C];
    Ctrl *p58;
} Mob;

typedef struct G3 {
    char pad00[0x24];
    float f24;
} G3;

typedef struct G2 {
    char pad00[0x54];
    G3 *p54;
} G2;

typedef struct Obj {
    char pad00[0x30];
    Vec3 pos30;
} Obj;

extern char D_0024F950[];
extern char D_002317F8[];
extern char D_00237968[];
extern char D_003AE0E0[];
extern G2 *D_00221E2C;
extern float D_00228F28;

extern int func_1DD8C0(Mob *o, Vec3 *a1, Vec3 *a2, Vec3 *a3);
extern int func_04E620(void *a, int *b, Mob *c, void *d, int e, void *f, float g);
extern void func_02A330(void *a0, void *a1);
extern void func_02A390(void *a0, void *a1, void *a2);
extern void func_07B490(int *sub, Vec3 *a1, Vec3 *a2, int a3, float f12);

void func_164E48(Mob *o)
{
    Vec3 normal;
    int out[4];
    Ctrl *s = o->p58;
    Vec3 *p = &s->v138;
    Vec3 *q;
    Vec3 *r;
    G2 *g;
    int old;
    int v;

    if ((func_1DD8C0(o, p, &normal, &o->v20) & 0xFF) == 0)
        return;
    if (s->cur->type[9] == 0xAE8C7B5D) {
        old = s->m144;
        v = func_04E620(D_0024F950, out, o, D_002317F8, 0, D_00237968, 15.0f);
        s->m144 = v;
        q = p;
        if (v != 0) {
            if (v != old)
                func_02A330(&s->m148, (void *)v);
            else
                func_02A390(&s->m148, (char *)v + 0x30, D_003AE0E0);
            g = D_00221E2C;
            r = &s->v138;

            s->v138.x = ((Obj *)s->m144)->pos30.x;
            r->z = ((Obj *)s->m144)->pos30.z;
            s->v138.y = g->p54->f24;
            normal.x = 0.0f;
            normal.y = 1.0f;
            normal.z = 0.0f;
            q = r;
        }
    } else {
        s->m144 = 0;
        q = p;
    }
    func_07B490(&s->sub110, q, &normal, 2, D_00228F28);
}
