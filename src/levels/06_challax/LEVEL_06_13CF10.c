/* USA LEVEL_06.REL copy of the LEVEL_16.REL source src/levels/16_multiplayer_01/LEVEL_16_12B570.c
   (LEVEL_16.REL 0x12B570, matched in PR #477), placed at 0x13CF10. Calls and data
   use this module's local addresses; the two float constants are this module's
   values (twice the LEVEL_16 ones). */
/* LEVEL_16:0x12B570 -- when the owner has the expected type, copies a position into its effect and arms it. */
struct Vec3 {
    float x, y, z;
};
struct Src {
    char pad[0x24];
    int type;
};
struct Res {
    char pad[0x40];
    int count;
    char pad44[0xB4];
    int id;
};
struct Fx {
    struct Res *res;
    struct Vec3 pos;
    char pad10[4];
    float a;
    float b;
};
struct Owner {
    char pad[0x40];
    struct Src *src;
    char pad44;
    unsigned char mode;
    char pad46[0x12];
    struct Fx *fx;
};
struct Flags {
    char pad[0xD];
    unsigned char v;
};
extern const int D_00209670;
extern struct Flags D_0021DCB0;
extern struct Res *func_022D30(int a, int b);

static __inline__ void Copy3(struct Vec3 *d, struct Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void func_12B570(struct Owner *o, struct Vec3 *p)
{
    struct Fx *fx;
    struct Res *r;
    float *d;
    int g;

    if (o->src->type != (int)0x802FD8C8)
        return;
    fx = o->fx;
    r = func_022D30(6, fx->res->id);
    Copy3(&fx->pos, p);
    r->count--;
    g = D_00209670;
    fx->a = 6.000239372253418f;
    fx->b = 0.7000139355659485f;
    o->mode = 5;
    if (g == 9) {
        if ((unsigned char)(D_0021DCB0.v - 1) < 0x3F)
            D_0021DCB0.v = 0x80;
    }
}
