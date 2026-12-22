/* RAC5 role
 * Symbol: func_146A38
 * Name: EmitTrailParticles
 * Kind: descriptive
 * Subsystem: Particles / Trail
 * Confidence: medium
 * Behavior: Emits three particles between the object and a given point. The
 *   first is placed at the object, the other two at 0.3 and 0.6 of the way
 *   from the point to the object, all moving opposite to the object direction.
 *   The particle style comes from a table row picked by the object state, and
 *   the emission mode is 1, 2 or 3 depending on the upgrade test and that same
 *   state.
 * Evidence: func_0F92A8 is called three times with the same record and
 *   emitter handle D_001F62AC, and nothing is done when that handle is
 *   negative. D_0020BB60 is indexed by the state value at 0x1C. The role of
 *   the test done by func_023C30 is not fully known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x146A38; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x146A38 */
typedef struct Fx {
    float pos[3];
    float f0c;
    float f10;
    float dir[3];
    float f20;
    void *f24;
} Fx;
typedef struct Link { char pad0[0xF8]; int fF8; } Link;
typedef struct St { Link *link; char pad4[0x18]; unsigned int f1C; char pad20[4]; unsigned char b24; } St;
typedef struct Obj {
    char pad0[0x20];
    float dir[3];
    char pad2c[4];
    float pos[3];
    char pad3c[0x1C];
    St *st;
} Obj;
typedef struct Row { char pad0[0x24]; int f24; char pad28[0x20]; } Row;
typedef struct Dst { char pad0[0x28]; int f28; } Dst;

extern int D_001F62AC;
extern Dst D_001F62B8;
extern const Row D_0020BB60[];
extern int func_023C30(int a, int b, int c);
extern void func_0F92A8(int a, Fx *fx, int mode, float x, float y);

static inline void vcopy(float *d, float *a)
{
    d[0] = a[0];
    d[1] = a[1];
    d[2] = a[2];
}

static inline void vneg(float *d, float *a)
{
    d[0] = -a[0];
    d[1] = -a[1];
    d[2] = -a[2];
}

void func_146A38(Obj *o, float *v)
{
    Fx fx;
    St *st;
    int m;

    if (D_001F62AC < 0) return;
    vcopy(fx.pos, o->pos);
    fx.f0c = 0.5f;
    fx.f10 = 0.550000011920929f;
    vneg(fx.dir, o->dir);
    fx.f20 = 0.9800000190734863f;
    st = o->st;
    D_001F62B8.f28 = D_0020BB60[st->f1C].f24;
    fx.f24 = &D_001F62B8;
    if (st->b24) {
        if (func_023C30(2, 1, o->st->link->fF8)) {
            m = 2;
            if (st->f1C >= 2) m = 1;
        } else {
            m = 3;
        }
    } else {
        m = 3;
    }
    func_0F92A8(D_001F62AC, &fx, m, 0.0f, 0.0f);
    fx.pos[0] = (o->pos[0] - v[0]) * 0.30000001192092896f + v[0];
    fx.pos[1] = (o->pos[1] - v[1]) * 0.30000001192092896f + v[1];
    fx.pos[2] = (o->pos[2] - v[2]) * 0.30000001192092896f + v[2];
    func_0F92A8(D_001F62AC, &fx, m, 0.0f, 0.0f);
    fx.pos[0] = (o->pos[0] - v[0]) * 0.6000000238418579f + v[0];
    fx.pos[1] = (o->pos[1] - v[1]) * 0.6000000238418579f + v[1];
    fx.pos[2] = (o->pos[2] - v[2]) * 0.6000000238418579f + v[2];
    func_0F92A8(D_001F62AC, &fx, m, 0.0f, 0.0f);
}
