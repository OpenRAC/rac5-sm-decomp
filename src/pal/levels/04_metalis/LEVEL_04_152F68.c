/* RAC5 role
 * Symbol: func_12B570
 * Name: StartBeeMineGloveUse
 * Kind: descriptive
 * Subsystem: Weapons / Bee Mine Glove
 * Confidence: high
 * Behavior: Copies the position, spends one use and starts timers near 5 and 0.7 before
 *   entering mode five. In level nine also changes a status byte from the range 1 to 63
 *   to 128.
 * Evidence: The class key identifies BeeMineGlove. Its update calls this helper and
 *   func_0242A8 supplies the variant count. The status byte's purpose is unclear.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x154268
 */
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
extern const int D_00234170;
extern struct Flags D_0024B730;
extern struct Res *func_0242A8(int a, int b);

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
    r = func_0242A8(6, fx->res->id);
    Copy3(&fx->pos, p);
    r->count--;
    g = D_00234170;
    fx->a = 5.0001993f;
    fx->b = 0.7000139355659485f;
    o->mode = 5;
    if (g == 9) {
        if ((unsigned char)(D_0024B730.v - 1) < 0x3F)
            D_0024B730.v = 0x80;
    }
}
