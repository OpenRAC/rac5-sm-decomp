/* RAC5 role
 * Symbol: func_13C638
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
 *   table (config/levels/class_callbacks.tsv). func_022400 returns the gadget
 *   record chosen by number 6 and the variant of the owning actor; that its
 *   count is ammunition is inferred from the decrement on use. The retained
 *   update of the class counts both timers down as cooldown and active time.
 *   D_001EB570 is the selector; the purpose of the byte in D_001FCE30 is
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x13C638; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x13C638 */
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
extern const int D_001EB570;
extern struct Flags D_001FCE30;
extern struct Res *func_022400(int a, int b);

static __inline__ void Copy3(struct Vec3 *d, struct Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void func_13C638(struct Owner *o, struct Vec3 *p)
{
    struct Fx *fx;
    struct Res *r;
    float *d;
    int g;

    if (o->src->type != (int)0x802FD8C8)
        return;
    fx = o->fx;
    r = func_022400(6, fx->res->id);
    Copy3(&fx->pos, p);
    r->count--;
    g = D_001EB570;
    fx->a = 6.000239372253418f;
    fx->b = 0.7000139355659485f;
    o->mode = 5;
    if (g == 9) {
        if ((unsigned char)(D_001FCE30.v - 1) < 0x3F)
            D_001FCE30.v = 0x80;
    }
}
