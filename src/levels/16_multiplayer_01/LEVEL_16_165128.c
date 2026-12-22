/* RAC5 role
 * Symbol: func_165128
 * Name: SpawnBreakEffectAndRelease
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Chooses a variant index: 1 without an owner record, 0 when
 *   func_112E00 returns 1, otherwise the index stored in the owner record. It
 *   starts one effect with that variant at the given point, fills a parameter
 *   block with the point's position, four scale values and a variant record,
 *   spawns 25 particles from it and then releases the object.
 * Evidence: func_0E9DF0 receives the global manager D_002E5494, the
 *   parameter block and the count 25, and func_06F940 clears the object's
 *   active flag and its link. The meaning of the variant index and of the four
 *   scale values is still unknown.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x165128; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x165128 */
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
extern Row D_001D64C8[];
extern Rec D_001D6478[];
extern char D_002E53F0[];
extern int D_002E5494;
extern int func_112E00(void);
extern void func_063008(Pt *p, char *g, Row *r);
extern void func_0E9DF0(int a, Fx *f, int n, float x, float y);
extern void func_06F940(Obj *o, int k);

static __inline__ void Copy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

void func_165128(Obj *o, Pt *p)
{
    Fx fx;
    Cfg *c;
    int i;

    c = *o->cfg;
    if (c == 0)
        i = 1;
    else if (func_112E00() == 1)
        i = 0;
    else
        i = c->i0FC;
    func_063008(p, D_002E53F0, &D_001D64C8[i]);
    fx.tbl = &D_001D6478[i];
    Copy3(fx.pos, p->pos);
    fx.b = 0.8f;
    fx.a = 0.3f;
    fx.e = p->pos[1];
    fx.d = 1.0f;
    fx.c = -1.0f;
    func_0E9DF0(D_002E5494, &fx, 0x19, 0.0f, 0.0f);
    func_06F940(o, 1);
}
