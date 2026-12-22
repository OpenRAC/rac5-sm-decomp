/* RAC5 role
 * Symbol: func_16C278
 * Name: SpawnBreakEffectAndRelease
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Chooses a variant index: 1 without an owner record, 0 when
 *   func_111BB8 returns 1, otherwise the index stored in the owner record. It
 *   starts one effect with that variant at the given point, fills a parameter
 *   block with the point's position, four scale values and a variant record,
 *   spawns 25 particles from it and then releases the object.
 * Evidence: func_0E7BB0 receives the global manager D_002E5844, the
 *   parameter block and the count 25, and func_06F008 clears the object's
 *   active flag and its link. The meaning of the variant index and of the four
 *   scale values is still unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x16C278; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x16C278 */
typedef struct {
    float pos[3];
    float a;
    float b;
    float c;
    float d;
    float e;
    void *tbl;
} Fx;
typedef struct {
    char pad0[0x30];
    float pos[3];
} Pt;
typedef struct {
    int pad0[0x3F];
    int i0FC;
} Cfg;
typedef struct {
    char pad0[0x58];
    Cfg **cfg;
} Obj;
typedef struct {
    char b[16];
} Row;
typedef struct {
    char b[0x28];
} Rec;
extern Row D_001D7868[];
extern Rec D_001D7818[];
extern char D_002E57A0[];
extern int D_002E5844;
extern int func_111BB8(void);
extern void func_061B18(Pt *p, char *g, Row *r);
extern void func_0E7BB0(int a, Fx *f, int n, float x, float y);
extern void func_06F008(Obj *o, int k);

static __inline__ void Copy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

void func_16C278(Obj *o, Pt *p)
{
    Fx fx;
    Cfg *c;
    int i;

    c = *o->cfg;
    if (c == 0)
        i = 1;
    else if (func_111BB8() == 1)
        i = 0;
    else
        i = c->i0FC;
    func_061B18(p, D_002E57A0, &D_001D7868[i]);
    fx.tbl = &D_001D7818[i];
    Copy3(fx.pos, p->pos);
    fx.b = 0.8f;
    fx.a = 0.3f;
    fx.e = p->pos[1];
    fx.d = 1.0f;
    fx.c = -1.0f;
    func_0E7BB0(D_002E5844, &fx, 0x19, 0.0f, 0.0f);
    func_06F008(o, 1);
}
