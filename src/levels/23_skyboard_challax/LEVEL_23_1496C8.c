/* RAC5 role
 * Symbol: func_1496C8
 * Name: StartBeeMineGloveUse
 * Kind: descriptive
 * Subsystem: Weapons / Bee Mine Glove
 * Confidence: high
 * Behavior: Does nothing unless the object is a BeeMineGlove. Otherwise
 *   copies the supplied vector into its state, takes one from the count of a
 *   gadget record, sets two timers and sets the object's mode to 5. When the
 *   global selector is 9 and a global byte is between 1 and 0x3F, also raises
 *   that byte to 0x80.
 * Evidence: The key 0x802FD8C8 belongs to BeeMineGlove in the class callback
 *   table (config/levels/class_callbacks.tsv). func_0226C8 returns the gadget
 *   record chosen by number 6 and the variant of the owning actor; that its
 *   count is ammunition is inferred from the decrement on use. The retained
 *   update of the class counts both timers down as cooldown and active time.
 *   D_001ED970 is the selector; the purpose of the byte in D_001FE3B0 is
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x1496C8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x1496C8 */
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
extern const int D_001ED970;
extern struct Flags D_001FE3B0;
extern struct Res *func_0226C8(int a, int b);

static __inline__ void Copy3(struct Vec3 *d, struct Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void func_1496C8(struct Owner *o, struct Vec3 *p)
{
    struct Fx *fx;
    struct Res *r;
    float *d;
    int g;

    if (o->src->type != (int)0x802FD8C8)
        return;
    fx = o->fx;
    r = func_0226C8(6, fx->res->id);
    Copy3(&fx->pos, p);
    r->count--;
    g = D_001ED970;
    fx->a = 6.000239372253418f;
    fx->b = 0.7000139355659485f;
    o->mode = 5;
    if (g == 9) {
        if ((unsigned char)(D_001FE3B0.v - 1) < 0x3F)
            D_001FE3B0.v = 0x80;
    }
}
