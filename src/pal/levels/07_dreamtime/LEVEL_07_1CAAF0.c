/* RAC5 role
 * Symbol: func_1CAAF0
 * Name: TrackSproutomaticContact
 * Kind: descriptive
 * Subsystem: Weapons / Sproutomatic
 * Confidence: high
 * Behavior: Keeps a sound at the beam contact point and checks two lists for affected
 *   objects. Stops the sound after 12 missed updates.
 * Evidence: UpdateSproutomaticBeam calls this after updating the ribbon. The Suck
 *   Cannon uses the same sound start and stop calls.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1CC000
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad0[0x24];
    Vec3 pos;
} Fx;

typedef struct {
    char pad0[0xC];
    Fx *fx;
} Ent;

typedef struct {
    char pad0[0x58];
    Ent *ent;
    char pad1[0x70 - 0x5C];
    float timer;
} Obj;

typedef struct {
    char pad0[0x14];
    float a, b, c, d;
} Tmpl;

typedef struct {
    char pad0[0xC];
    char *base;
    char pad1[0x30 - 0x10];
    int n;
} Group;

extern char D_003ADDA0[];
extern Group *D_0021DA88;
extern Group *D_0021DA84;

extern int func_06CF20(void *a, Vec3 *out);
extern void func_082CA0(Fx *fx);
extern struct GDE_Sound *func_12D068(unsigned id);
extern void func_082B38(Obj *o, Tmpl *t, Fx **slot, int a, int b, int c, int d, int e,
                        float f0, float f1, float f2, float f3);
extern int func_1717E8(void *p, Vec3 *v);
extern void *func_1C95C0(void);
extern void func_1C9228(void *a, void *b);
extern int func_1C9120(void *p, Vec3 *v);
extern void func_1C91B8(void *p);

void func_1CAAF0(Obj *o)
{
    Vec3 v;
    Ent *e;
    Tmpl *t;
    Fx *fx;
    char *p;
    char *end;

    e = o->ent;
    if (func_06CF20(D_003ADDA0, &v) == 0) {
        if (e->fx == 0)
            return;
        o->timer = o->timer - 1.0f;
        if (o->timer <= 0.0f)
            func_082CA0(e->fx);
        return;
    }
    fx = e->fx;
    if (fx == 0) {
        t = ((Tmpl *)func_12D068(0x40077AC9));
        if (t)
            func_082B38(o, t, &e->fx, 0, 0, 0, 1, 1, t->a, t->b, t->c, t->d);
        fx = e->fx;
    }
    if (fx) {
        Vec3 *pp = &fx->pos;
        pp->x = v.x;
        pp->y = v.y;
        pp->z = v.z;
        o->timer = 12.0f;
    }
    if (D_0021DA88) {
        int n = D_0021DA88->n;
        char *base = D_0021DA88->base;
        end = base + (n << 7);
        for (p = base; p != end; p += 0x80) {
            if (func_1717E8(p, &v)) {
                if (func_1C95C0()) {
                    func_1C9228(func_1C95C0(), p);
                    return;
                }
            }
        }
    }
    if (D_0021DA84) {
        int n = D_0021DA84->n;
        char *base = D_0021DA84->base;
        end = base + (n << 7);
        for (p = base; p != end; p += 0x80) {
            if (func_1C9120(p, &v)) {
                func_1C91B8(p);
                break;
            }
        }
    }
}
