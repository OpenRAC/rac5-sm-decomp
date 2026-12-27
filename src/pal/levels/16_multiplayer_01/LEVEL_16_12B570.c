/* RAC5 role
 * Symbol: func_12B570
 * Name: StartBeeMineThrow
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Stores the target, consumes one round and enters throw mode 5. Sets the
 *   reload delay to about 2.5 seconds and the cooldown to 0.35 seconds.
 * Evidence: UpdateBeeMineGlove passes the hit position on a fire press. Only source type
 *   0x802FD8C8 reaches the ammunition decrement.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x12C7F0
 */
/* LEVEL_16:0x12C7F0 -- when the owner has the expected type, copies a position into its effect and arms it. */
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
extern const int D_001D04A0;
extern struct Flags D_001DFC30;
extern struct Res *func_0220C8(int a, int b);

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
    r = func_0220C8(6, fx->res->id);
    Copy3(&fx->pos, p);
    r->count--;
    g = D_001D04A0;
    fx->a = 2.5000997f;
    fx->b = 0.35000696778297424f;
    o->mode = 5;
    if (g == 9) {
        if ((unsigned char)(D_001DFC30.v - 1) < 0x3F)
            D_001DFC30.v = 0x80;
    }
}
