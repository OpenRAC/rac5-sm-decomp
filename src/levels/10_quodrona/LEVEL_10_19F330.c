/* RAC5 role
 * Symbol: func_19F330
 * Name: UpdateAttachedEffects
 * Kind: inferred
 * Subsystem: Level objects / Attached effects
 * Confidence: medium
 * Behavior: When the object has a source matrix and its per-index value in
 *   D_0022E428 is positive, copies the matrix into the object's state, moves
 *   its position by the offset in D_0022E498, and creates the attached objects
 *   once through func_0E9940. Every attached object then gets the matrix as
 *   its anchor and a velocity made from D_00220E28 scaled by the negated
 *   per-index value, and is stepped with func_0E9A80. Otherwise the attached
 *   objects are released with func_19F538. The flag D_0021180C records whether
 *   they exist.
 * Evidence: func_0E9940 allocates objects into an array and func_0E9A80
 *   steps one of them, with the count taken from the table D_0022E460. What
 *   the matrix and the per-index value belong to in the game is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x19F330; one complete USA placement
 */

/* LEVEL_10.REL:0x19F330 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct M {
    float f[16];
} M;

typedef struct Sub {
    float v[3];
    char pad1[4];
    M *m;
} Sub;

typedef struct Child {
    char pad0[0x30];
    Sub s;
} Child;

typedef struct St {
    char pad0[0x58];
    M *src;
    char pad1[0xA8 - 0x5C];
    M dst;
    Child *kids[1];
} St;

typedef struct Obj {
    char pad0[0x45];
    unsigned char idx;
    char pad1[0x58 - 0x46];
    St *st;
} Obj;

typedef struct Tab {
    char pad[0x2C];
    unsigned int count;
} Tab;

extern float D_0022E428[];
extern const Vec3 D_0022E498;
extern const Tab D_0022E460;
extern float D_00220E28[3];
extern unsigned char D_0021180C;

extern void func_123D68(Vec3 *dst, const M *mat, const Vec3 *v);
extern int func_0E9940(Child **kids, const Tab *t, M *m, int a, int b, int c);
extern void func_0E9A80(Child *c);
extern void func_19F538(Obj *o);

void func_19F330(Obj *o)
{
    St *st = o->st;
    M *src = st->src;
    M *dst;
    unsigned int i;
    float k;
    Child *c;
    Sub *q;

    if (src != 0 && D_0022E428[o->idx] > 0.0f) {
        dst = &st->dst;
        dst->f[8] = src->f[8];
        dst->f[9] = src->f[9];
        dst->f[10] = src->f[10];
        dst->f[11] = src->f[11];
        dst->f[0] = src->f[0];
        dst->f[1] = src->f[1];
        dst->f[2] = src->f[2];
        dst->f[3] = src->f[3];
        dst->f[4] = src->f[4];
        dst->f[5] = src->f[5];
        dst->f[6] = src->f[6];
        dst->f[7] = src->f[7];
        dst->f[12] = src->f[12];
        dst->f[13] = src->f[13];
        dst->f[14] = src->f[14];
        dst->f[15] = src->f[15];
        func_123D68((Vec3 *)&dst->f[12], dst, &D_0022E498);
        if (!D_0021180C)
            func_0E9940(st->kids, &D_0022E460, &st->dst, 1, 1, 1);
        for (i = 0; i < D_0022E460.count; i++) {
            c = st->kids[i];
            if (c != 0) {
                q = &c->s;
                q->m = &st->dst;
                k = -D_0022E428[o->idx];
                q->v[0] = k * D_00220E28[0];
                q->v[1] = k * D_00220E28[1];
                q->v[2] = k * D_00220E28[2];
                func_0E9A80(c);
            }
        }
        D_0021180C = 1;
    } else {
        func_19F538(o);
        D_0021180C = 0;
    }
}
