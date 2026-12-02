/* USA LEVEL_04.REL 0x1DD8C0, 216 bytes.
 * Measured with pinned/gnu-ee-trial (-O2 -G0).
 * Byte-exact at the representative link.
 * Integrate the placement-local bindings for the three helper names and review the resulting source role before the complete program gate.
 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z;
} LaunchVec3;

typedef struct Obj Obj;
typedef struct Obj1DD598 Obj1DD598;
typedef struct Mob176F08 Mob176F08;

typedef struct {
    char pad00[0xC];
    unsigned short flags;
} Sub;

typedef struct {
    struct SweepObject *child;
    char pad04[0xC8];
    Sub sub;
} Rec;

typedef struct SweepObject {
    char pad00[0x30];
    float pos[3];
    char pad3C[0x1C];
    Rec *rec;
} SweepObject;

extern void func_1DD510(Obj *o, LaunchVec3 *out, LaunchVec3 *dir);
extern int func_1DD6E8(Obj *o, float *hit, float *normal, float *from, float *to);
extern void func_1DD598(Obj1DD598 *o, float *out, float *dir);

int func_1DD8C0(Mob176F08 *o, Vec3 *hit, Vec3 *normal, Vec3 *dir)
{
    LaunchVec3 prediction;
    Rec *r;
    Sub *s;
    float *from;
    int ok;

    r = ((SweepObject *)o)->rec;
    s = &r->sub;
    from = r->child->pos;
    s->flags |= 8;
    func_1DD510((Obj *)o, &prediction, (LaunchVec3 *)dir);
    ok = func_1DD6E8((Obj *)o, &hit->x, &normal->x, from, &prediction.x);
    if (ok) {
        s->flags &= ~8;
        return 1;
    }
    func_1DD598((Obj1DD598 *)o, &hit->x, &dir->x);
    ok = func_1DD6E8((Obj *)o, &hit->x, &normal->x, &prediction.x, &hit->x);
    s->flags &= ~8;
    return ok;
}
