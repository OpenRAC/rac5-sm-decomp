/* RAC5 role
 * Symbol: func_06CBF8
 * Name: SpawnTextureParticle
 * Kind: descriptive
 * Subsystem: Particles / Creation
 * Confidence: medium
 * Behavior: Creates one particle at the position of a source with a texture
 *   chosen at random from the list of its settings. Sets color and size,
 *   computes the second point with func_06CE68, installs the update callback
 *   func_06D460 and stores owner, settings and source. Returns the particle,
 *   or 0 when none is left.
 * Evidence: func_08C9C8 returns a cleared particle record for a layer, a
 *   blend mode and a texture number. The texture numbers come from D_00263C80.
 *   What func_06CE68 computes was not read in detail.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x06CBF8; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x06CBF8 */
struct Vec3 {
    float x, y, z;
};
struct Link {
    void *owner;
    void *def;
    void *pos;
    int zero;
    void *src;
};
struct Fx {
    void (*fn)(void *particle);
    char pad4[4];
    int f8;
    struct Vec3 pos;
    char pad18[0];
    float f18;
    int f1C;
    struct Vec3 pos2;
    float f2C;
    struct Link link;
};
struct Def {
    char pad0[4];
    int f4;
    char pad8[0x3C];
    float f44;
    int *list;
    unsigned count;
};
struct Src {
    char pad[0x20];
    struct Vec3 pos;
};
struct Ent {
    unsigned short id;
    unsigned short pad;
};
extern struct Ent D_00263C80[];
extern struct Fx *func_08C9C8(int a, int b, int c, int d, int e);
extern void func_06CE68(struct Vec3 *a, struct Vec3 *b, void *c, struct Def *d);
extern void func_06D460(void *particle);
extern int rand(void);

struct Fx *func_06CBF8(void *owner, struct Def *def, struct Src *src)
{
    struct Fx *fx;
    unsigned r;
    int n;
    struct Vec3 *s;
    struct Vec3 *d;
    struct Link *lk;

    n = def->count;
    if (n != 0) {
        r = rand() % n;
    } else {
        r = 0;
    }
    fx = func_08C9C8(0, 1, D_00263C80[def->list[r]].id, 1, 1);
    if (fx == 0) {
        return 0;
    }
    fx->f18 = fx->f2C = def->f44;
    fx->f8 = fx->f1C = def->f4;
    fx->fn = func_06D460;
    s = &src->pos;
    d = &fx->pos;
    fx->pos.x = s->x;
    d->y = s->y;
    d->z = s->z;
    func_06CE68(s, &fx->pos2, owner, def);
    fx->link.owner = owner;
    lk = &fx->link;
    lk->src = src;
    lk->def = def;
    lk->pos = s;
    lk->zero = 0;
    return fx;
}
