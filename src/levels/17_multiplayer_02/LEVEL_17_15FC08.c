/* RAC5 role
 * Symbol: func_15FC08
 * Name: SpawnBreakEffectAndRelease
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Chooses a variant index: 1 without an owner record, 0 when
 *   func_112590 returns 1, otherwise the index stored in the owner record. It
 *   starts one effect with that variant at the given point, fills a parameter
 *   block with the point's position, four scale values and a variant record,
 *   spawns 25 particles from it and then releases the object.
 * Evidence: func_0E8D18 receives the global manager D_002D69EC, the
 *   parameter block and the count 25, and func_06FF78 clears the object's
 *   active flag and its link. The meaning of the variant index and of the four
 *   scale values is still unknown.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x15FC08; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x15FC08 */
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
extern Row D_001C8888[];
extern Rec D_001C8838[];
extern char D_002D6948[];
extern int D_002D69EC;
extern int func_112590(void);
extern void func_0629F8(Pt *p, char *g, Row *r);
extern void func_0E8D18(int a, Fx *f, int n, float x, float y);
extern void func_06FF78(Obj *o, int k);

static __inline__ void Copy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

void func_15FC08(Obj *o, Pt *p)
{
    Fx fx;
    Cfg *c;
    int i;

    c = *o->cfg;
    if (c == 0)
        i = 1;
    else if (func_112590() == 1)
        i = 0;
    else
        i = c->i0FC;
    func_0629F8(p, D_002D6948, &D_001C8888[i]);
    fx.tbl = &D_001C8838[i];
    Copy3(fx.pos, p->pos);
    fx.b = 0.8f;
    fx.a = 0.3f;
    fx.e = p->pos[1];
    fx.d = 1.0f;
    fx.c = -1.0f;
    func_0E8D18(D_002D69EC, &fx, 0x19, 0.0f, 0.0f);
    func_06FF78(o, 1);
}
