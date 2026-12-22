/* RAC5 role
 * Symbol: func_0E9F50
 * Name: SpawnCenteredParticles
 * Kind: inferred
 * Subsystem: Particles / Creation
 * Confidence: medium
 * Behavior: Creates the configured number of particles at one position and,
 *   when an output array is given, stores them there. Each particle gets its
 *   update callback and settings and is initialized with func_0EA2A0. Returns
 *   the number created; it stops when no particle is left.
 * Evidence: func_093F38 returns a cleared particle record for a layer, a
 *   blend mode and a texture number, here the one at 0x80 of D_002A11C0. The
 *   meaning of the settings record is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0E9F50; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0E9F50 */
struct Vec3 {
    float x, y, z;
};
struct Sub {
    char padc[0xC];
    void *cfg;
    int f10;
    char pad14[0x11];
    unsigned char b25;
};
struct Obj {
    void *vt;
    char pad4[8];
    struct Vec3 pos;
    char pad18[0x18];
    struct Sub s;
};
struct Cfg {
    char pad[0x34];
    unsigned n;
};
struct G {
    char pad[0x80];
    unsigned short h80;
};
extern struct G D_002A11C0;
extern char D_000EA160;
extern struct Obj *func_093F38(int a, int b, int c, int d, int e);
extern void func_0EA2A0(struct Obj *o);

unsigned func_0E9F50(struct Obj **out, struct Cfg *cfg, struct Vec3 *pos)
{
    struct Obj **p;
    unsigned n;
    struct Obj *o;
    struct Vec3 *d;
    struct Sub *sub;

    p = out;
    n = 0;
    while (n < cfg->n && (o = func_093F38(2, 3, D_002A11C0.h80, 1, 1)) != 0) {
        o->vt = &D_000EA160;
        d = &o->pos;
        sub = &o->s;
        o->pos.x = pos->x;
        d->y = pos->y;
        d->z = pos->z;
        sub->cfg = cfg;
        sub->f10 = 0;
        sub->b25 = 0;
        func_0EA2A0(o);
        if (out != 0) {
            *p = o;
        }
        p++;
        n++;
    }
    return n;
}
