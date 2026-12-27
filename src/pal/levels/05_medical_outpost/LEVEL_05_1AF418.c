/* RAC5 role
 * Symbol: func_1AF418
 * Name: ReadSproutomaticTarget
 * Kind: inferred
 * Subsystem: Actors / Targeting
 * Confidence: medium
 * Behavior: Returns the shared target value while the active record has its first flag
 *   set and is in state one. Returns zero otherwise.
 * Evidence: SproutUpdate and UpdateTargetPresenceTimer use this query. The type of the
 *   target value is uncertain.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x1B08C0
 */
/* RAC5 role
 * Symbol: func_1AF450
 * Name: UpdateSproutomaticBeam
 * Kind: inferred
 * Subsystem: Weapons / Sproutomatic
 * Confidence: medium
 * Behavior: Updates the ribbon from joint seven to a position 0.2 units along the view
 *   axis from the apparent aim point. Adds four textured bands in state one.
 * Evidence: UpdateRibbonTrail receives both endpoints. The DrawTexturedBand loop
 *   advances through four entries and four handles.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x1B08F8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Act { char pad0[0x46]; unsigned char b46; char pad47[0x1D]; unsigned int flags; } Act;
typedef struct Sup { char pad0[0x46]; unsigned char b46; char pad47[0x11]; struct Hw *p58; } Sup;
typedef struct Hw { char pad0[4]; unsigned short h[4]; } Hw;
typedef struct Ent { float x, y, z; char padC[2]; unsigned short hE; } Ent;
typedef struct Mat { float r[4][4]; } Mat;
typedef struct Veh { float m[16]; } Veh;

extern Act *D_001F7E70;
extern int D_0038FA14;
extern char D_0038F820[];
extern char D_001F7E60[];
extern Ent D_00214A60[];
typedef struct Gst { char pad0[0x1B4]; float v[3]; } Gst;
extern Gst D_00220E40;

extern void func_07A738(void *o, float *buf, int n);
extern float *func_0390A8(void);
extern void func_0699D8(void *a, float *b, float *c, int d);
extern void func_1AF630(void *o);
extern void func_069AF0(void *a);
extern void func_071AD0(void *a, Mat *m, float x, float y, float z, int h, int g, int t);

int func_1AF418(void)
{
    Act *a;

    a = D_001F7E70;
    if (!(a->flags & 1) || a->b46 != 1)
        return 0;
    return D_0038FA14;
}

void func_1AF450(Sup *o)
{
    Hw *hw;
    float *v;
    float *q;
    float *dv;
    float *r0;
    Gst *g;
    Ent *e;
    unsigned short *hp;
    float p[4];
    float p1[3];
    Mat m;
    unsigned int i;

    hw = o->p58;
    func_07A738(o, p, 7);
    g = &D_00220E40;
    v = func_0390A8();
    q = v + 8;
    p1[0] = g->v[0] + q[0] * (0.16666667f * STEP);
    dv = g->v;
    p1[1] = dv[1] + q[1] * (0.16666667f * STEP);
    p1[2] = dv[2] + q[2] * (0.16666667f * STEP);
    func_0699D8(D_0038F820, p, p1, o->b46 == 1);
    func_1AF630(o);
    func_069AF0(D_0038F820);
    if (o->b46 == 1) {
        r0 = v + 4;
        m.r[1][0] = v[8];
        m.r[1][1] = q[1];
        m.r[1][2] = q[2];
        m.r[1][3] = q[3];
        m.r[0][0] = v[4];
        m.r[0][1] = r0[1];
        m.r[0][2] = r0[2];
        m.r[0][3] = r0[3];
        m.r[2][0] = v[0];
        m.r[2][1] = v[1];
        m.r[2][2] = v[2];
        m.r[2][3] = v[3];
        m.r[3][0] = p[0];
        m.r[3][1] = p[1];
        m.r[3][2] = p[2];
        m.r[3][3] = 1.0f;
        e = D_00214A60;
        hp = hw->h;
        i = 0;
        do {
            func_071AD0(D_001F7E60, &m, e->x, e->y, e->z, e->hE, *hp, 0);
            i++;
            e++;
            hp++;
        } while (i < 4);
    }
}
